# Blood Launcher

An application launcher for KDE Plasma on Wayland, written in [Blood](https://github.com/anomalyco/blood).
It starts in under a tenth of a second when you press the shortcut and exits when it closes, so
nothing runs in the background.

| Key | Action |
|---|---|
| Meta+Space | open, or close when open |
| letters | search names, initials (`vsc`) and keywords (`navigateur`) |
| ↑ ↓ Tab, Page up/down, wheel | move |
| Enter or click | start the app |
| Escape or click outside | close |

Apps you use often and recently come first (`~/.local/state/blood-launcher/uses`).

## Build and install

    tools/build-wgpu     # once: builds the graphics library, then prints the sudo commands to install it
    make install         # in ~/.local/share/blood-launcher
    make uninstall       # also removes the icon cache and the usage history

Needs Blood 0.0.28 in `~/.blood`, `wgpu-native` v29 in `/usr/local`, clang and lld 21, and the development files of librsvg,
gdk-pixbuf, cairo, freetype, harfbuzz, fontconfig and xcb-randr.

Change the shortcut in System Settings → Shortcuts → "Lanceur Blood".

## Develop

    make test            # unit tests
    make check-desktop   # simulated mouse and keyboard in a private, invisible KWin
    build/launcher shot panel.png firefox          # draw the panel to a file
    build/launcher list firefox                    # print search results
    tools/icon-sheet icons.png                     # draw all icons
    OUT=times.txt tools/private-kwin tools/measure; tools/show-times times.txt

`main.blood` runs the window, `panel.blood` draws it, `apps.blood` reads the installed apps,
`search.blood` ranks them, `icons.blood` finds icons and `native/render-icons.c` draws them into a
cache.

Set `LAUNCHER_LOG=1` to print the time of each start-up step.
