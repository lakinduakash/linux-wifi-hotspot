"""Exercise the built app on a private bus, without touching the live hotspot."""
import os
from pathlib import Path
import subprocess as sp
import tempfile
import time
import dbus.service
from dbus.mainloop.glib import DBusGMainLoop
from gi.repository import GLib

DBusGMainLoop(set_as_default=True)
bus = dbus.SessionBus()
watcher = 'org.kde.StatusNotifierWatcher'
name = dbus.service.BusName(watcher, bus)

class Watcher(dbus.service.Object):
    owner = None

    @dbus.service.method(watcher, in_signature='s', out_signature='', sender_keyword='sender')
    def RegisterStatusNotifierItem(self, path, sender=None):
        self.owner = sender
        self.path = path

host = Watcher(bus, '/StatusNotifierWatcher')
app = Path(__file__).resolve().parents[1] / 'build/tray-fixture'

def until(condition):
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        GLib.MainContext.default().iteration(False)
        assert process.poll() is None, 'application exited early'
        if condition():
            return
        time.sleep(.02)
    raise AssertionError(condition.__doc__ or 'tray condition timed out')

with tempfile.TemporaryDirectory() as tmp:
    home = Path(tmp)
    for tool, body in {'pkexec': """case "$*" in
        *--list-running*) if test -f active; then echo '123 wlan0 ap0'; fi;;
        *--stop*) echo stop >> actions; rm -f active;;
        *--mkconfig*) exit 0;;
        *--config*) echo start >> actions; touch active; echo AP-ENABLED
            while test -f active; do sleep 0.05; done;;
        *) exit 1;;
    esac""", 'create_ap': 'exit 1', 'iw': 'echo Interface wlan0'}.items():
        path = home / tool
        path.write_text('#!/bin/sh\n' + body + '\n')
        path.chmod(0o700)
    (home / 'fixture.conf').write_text('SSID=TestOnly\nPASSPHRASE=test-only\nWIFI_IFACE=wlan0\nINTERNET_IFACE=lo\n')
    env = dict(os.environ, HOME=tmp, XDG_CONFIG_HOME=tmp, PATH=tmp+':'+os.environ['PATH'])
    process = sp.Popen([app], env=env, cwd=tmp, stdout=sp.DEVNULL)
    try:
        until(lambda: host.owner)
        item = bus.get_object(host.owner, host.path)
        props = dbus.Interface(item, 'org.freedesktop.DBus.Properties')
        menu_path = props.Get('org.kde.StatusNotifierItem', 'Menu')
        menu = dbus.Interface(bus.get_object(host.owner, menu_path), 'com.canonical.dbusmenu')
        def controls():
            children = menu.GetLayout(0, -1, [])[1][2]
            return {str(fields.get('label')): i for i, fields, _ in children if fields.get('enabled', True)}
        def click(label):
            menu.Event(controls()[label], 'clicked', dbus.Int32(0, variant_level=1), 0)
        until(lambda: 'Start Hotspot' in controls())
        click('Start Hotspot')
        until(lambda: 'Stop Hotspot' in controls())
        assert 'Open' in controls() and 'Quit' in controls()
        click('Stop Hotspot')
        until(lambda: 'Start Hotspot' in controls())
        assert (home / 'actions').read_text() == 'start\nstop\n'
        click('Quit')
        assert process.wait(timeout=4) == 0
        print('D-Bus tray registration, start, stop and quit passed')
    finally:
        (home / 'active').unlink(missing_ok=True)
        if process.poll() is None:
            process.terminate()
            process.wait(timeout=3)