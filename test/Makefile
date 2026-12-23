CC=gcc
PKGCONFIG = $(shell which pkg-config)

CFLAGS += `pkg-config --cflags gtk+-3.0` -I./../src/ui

LDFLAGS += `pkg-config --libs gtk+-3.0 --libs x11` -lstdc++ -lpng -lqrencode


ODIR=./../build

# Determine this makefile's path.
# Be sure to place this BEFORE `include` directives, if any.
THIS_FILE := $(lastword $(MAKEFILE_LIST))

_OBJ = util.o test_util.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))


.DEFAULT_GOAL := all
.PHONY: clean tray-test

tray-test:
	$(CC) -fsyntax-only ../src/ui/tray.c $(CFLAGS)
	mkdir -p $(ODIR)
	$(CC) -DHAVE_APPINDICATOR test_tray.c -o $(ODIR)/test-tray `pkg-config --cflags --libs ayatana-appindicator3-0.1 gtk+-3.0`
	NO_AT_BRIDGE=1 GIO_USE_VFS=local GDK_BACKEND=x11 timeout 15 dbus-run-session -- xvfb-run -a $(ODIR)/test-tray
	NO_AT_BRIDGE=1 GIO_USE_VFS=local GDK_BACKEND=x11 sh single-instance.sh
	$(CXX) -DCONFIG_FILE_NAME='"fixture.conf"' -c ../src/ui/read_config.cpp -o $(ODIR)/fixture.o
	$(CXX) -o $(ODIR)/tray-fixture $(addprefix $(ODIR)/,main.o tray.o ui.o h_prop.o util.o fixture.o about_ui.o qr_ui.o qrgen.o resources.o) $(LDFLAGS) `pkg-config --libs ayatana-appindicator3-0.1`
	NO_AT_BRIDGE=1 GIO_USE_VFS=local GDK_BACKEND=x11 timeout 22 dbus-run-session -- xvfb-run -a /usr/bin/python3 tray_session.py

all: $(OBJ) test


$(ODIR)/util.o: ../src/ui/util.c
	$(CC) -c $? -o $@ $(CFLAGS)

$(ODIR)/test_util.o: test_util.c
	$(CC) -c $? -o $@ $(CFLAGS)

test: $(OBJ)
	$(CC) -o $(ODIR)/test $^
	@$(ODIR)/test

clean:
	rm -f $(OBJ)
	rm -f $(ODIR)/test

