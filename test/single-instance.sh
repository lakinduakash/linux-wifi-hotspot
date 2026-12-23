#!/bin/sh
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [ -z "${SINGLE_INSTANCE_ISOLATED:-}" ]; then
    command -v dbus-run-session >/dev/null || { echo 'dbus-run-session is required' >&2; exit 1; }
    command -v xvfb-run >/dev/null || { echo 'xvfb-run is required' >&2; exit 1; }
    exec dbus-run-session -- xvfb-run -a env SINGLE_INSTANCE_ISOLATED=1 sh "$0"
fi

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT HUP INT TERM
cat >"$work/stub.c" <<'EOF'
#include <gtk/gtk.h>
GObject *window;
int initUi(int argc, char **argv) {
    (void)argc; (void)argv;
    gtk_init(NULL, NULL);
    window = G_OBJECT(gtk_window_new(GTK_WINDOW_TOPLEVEL));
    gtk_window_set_title(GTK_WINDOW(window), "single-instance-test");
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_widget_show(GTK_WIDGET(window));
    gtk_widget_hide(GTK_WIDGET(window));
    g_file_set_contents(g_getenv("READY_MARKER"), "ready", -1, NULL);
    gtk_main();
    return 0;
}
EOF
cat >"$work/wrap.c" <<'EOF'
#include <gtk/gtk.h>
#include <stdio.h>
extern void __real_gtk_window_present(GtkWindow *window);
void __wrap_gtk_window_present(GtkWindow *window) {
    __real_gtk_window_present(window);
    if (!gtk_widget_get_visible(GTK_WIDGET(window))) return;
    const char *path = g_getenv("PRESENT_MARKER");
    FILE *f = fopen(path, "w");
    if (f) { fputs("presented", f); fclose(f); }
}
EOF
cc $(pkg-config --cflags gtk+-3.0 gio-2.0) "$root/src/ui/main.c" "$work/stub.c" "$work/wrap.c" -o "$work/app" $(pkg-config --libs gtk+-3.0 gio-2.0) -Wl,--wrap=gtk_window_present
export HOME="$work/home" XDG_CONFIG_HOME="$work/config" XDG_CACHE_HOME="$work/cache"
export READY_MARKER="$work/ready" PRESENT_MARKER="$work/presented"
mkdir -p "$HOME" "$XDG_CONFIG_HOME" "$XDG_CACHE_HOME"
"$work/app" & first=$!
cleanup() { kill "$first" 2>/dev/null || :; wait "$first" 2>/dev/null || :; rm -rf "$work"; }
trap cleanup EXIT HUP INT TERM
for i in $(seq 1 100); do
    test ! -f "$READY_MARKER" || break
    sleep 0.05
done
test -f "$READY_MARKER"
timeout 8 "$work/app"
kill -0 "$first"
test -f "$PRESENT_MARKER" || { echo 'FAIL: second launch did not call gtk_window_present on existing instance' >&2; exit 1; }
echo 'PASS: second launch activated and presented existing GTK window'