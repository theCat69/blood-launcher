// Presses keys in the private KWin (tools/private-kwin). Arguments are evdev key codes; "wN" waits N ms.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wayland-client.h>
#include "fake-input.h"
static struct org_kde_kwin_fake_input *fake;
static void add(void *d, struct wl_registry *r, uint32_t name, const char *i, uint32_t v) {
    (void)d;
    if (!strcmp(i, "org_kde_kwin_fake_input")) fake = wl_registry_bind(r, name, &org_kde_kwin_fake_input_interface, v < 4 ? v : 4);
}
static void gone(void *d, struct wl_registry *r, uint32_t n) { (void)d; (void)r; (void)n; }
int main(int argc, char **argv) {
    static const struct wl_registry_listener l = { add, gone };
    struct wl_display *dpy = wl_display_connect(NULL);
    if (!dpy) return 1;
    wl_registry_add_listener(wl_display_get_registry(dpy), &l, NULL);
    wl_display_roundtrip(dpy);
    if (!fake) { fprintf(stderr, "no fake input\n"); return 2; }
    org_kde_kwin_fake_input_authenticate(fake, "type-keys", "launcher test");
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == 'w') { usleep((useconds_t)atoi(argv[i] + 1) * 1000u); continue; }
        for (uint32_t down = 1; down < 2; down--) {
            org_kde_kwin_fake_input_keyboard_key(fake, (uint32_t)atoi(argv[i]), down);
            wl_display_roundtrip(dpy);
            usleep(15000);
        }
    }
    return 0;
}
