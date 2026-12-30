# make: build. make install / make uninstall: for this user, with the shortcut Meta+M.
# make test: unit tests. make check-desktop: tests in a private KWin.
BLOOD := $(HOME)/.blood/bin/blood
export BLOOD_CC := clang-21
DIR := $(HOME)/.local/share/blood-launcher
APPS := $(HOME)/.local/share/applications
ENTRY := net.local.blood-launcher.desktop
ICONS := $(HOME)/.local/share/icons/hicolor/scalable/apps
ICON := net.local.blood-launcher.svg
SOURCES := $(wildcard *.blood) package.lock

all: build/launcher build/render-icons build/fonts

build/launcher: $(SOURCES)
	mkdir -p build
	$(BLOOD) build launcher.main --release -o $@

build/render-icons: native/render-icons.c
	mkdir -p build
	gcc -O2 -Wall -Wextra $< -o $@ $$(pkg-config --cflags --libs librsvg-2.0 gdk-pixbuf-2.0 cairo)

build/fonts: $(wildcard fonts/*)
	mkdir -p $@
	cp fonts/* $@/
	touch $@

test:
	$(BLOOD) check launcher
	$(BLOOD) test launcher

check-desktop: all build/type-keys
	tools/private-kwin tools/test-input
	tools/private-kwin tools/test-launch

build/type-keys: tools/type-keys.c tools/fake-input.xml
	wayland-scanner client-header tools/fake-input.xml build/fake-input.h && wayland-scanner private-code tools/fake-input.xml build/fake-input.c
	gcc -Wall -Ibuild tools/type-keys.c build/fake-input.c -lwayland-client -o $@

install: all
	mkdir -p $(DIR)/fonts $(APPS) $(ICONS)
	install -m 755 build/launcher build/render-icons $(DIR)/
	install -m 644 fonts/* $(DIR)/fonts/
	install -m 644 data/$(ICON) $(ICONS)/
	sed 's|@DIR@|$(DIR)|' data/$(ENTRY) > $(APPS)/$(ENTRY)
	kbuildsycoca6

uninstall:
	rm -rf $(DIR) $(APPS)/$(ENTRY) $(ICONS)/$(ICON) $(HOME)/.cache/blood-launcher $(HOME)/.local/state/blood-launcher
	kbuildsycoca6

.PHONY: all test check-desktop install uninstall
