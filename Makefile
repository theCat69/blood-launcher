# make: build. make test: unit tests. make check-desktop: tests in a private KWin.
BLOOD := $(HOME)/.blood/bin/blood
export BLOOD_CC := $(CURDIR)/tools/wgpu-clang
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

.PHONY: all test
