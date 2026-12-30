# make: build. make install / make uninstall: for this user, with the shortcut Meta+Space.
# make test: unit tests. make check-desktop: tests in a private KWin.
BLOOD := $(HOME)/.blood/bin/blood
export BLOOD_CC := $(CURDIR)/tools/wgpu-clang
DIR := $(HOME)/.local/share/blood-launcher
APPS := $(HOME)/.local/share/applications
ENTRY := net.local.blood-launcher.desktop
SOURCES := $(wildcard *.blood) $(shell find vendor -type f)

all: build/launcher build/render-icons build/fonts

build/launcher: $(SOURCES) tools/wgpu-clang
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
	mkdir -p $(DIR)/fonts $(APPS)
	install -m 755 build/launcher build/render-icons $(DIR)/
	install -m 644 fonts/* $(DIR)/fonts/
	sed 's|@DIR@|$(DIR)|' data/$(ENTRY) > $(APPS)/$(ENTRY)
	kbuildsycoca6

uninstall:
	rm -rf $(DIR) $(APPS)/$(ENTRY) $(HOME)/.cache/blood-launcher $(HOME)/.local/state/blood-launcher
	kbuildsycoca6

.PHONY: all test check-desktop install uninstall
