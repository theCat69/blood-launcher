// render-icons SIZE FILE...: writes each image to standard output as SIZE x SIZE straight RGBA
// pixels, one after the other. A file that cannot be drawn comes out fully transparent.
// It is a separate program so the launcher never loads these libraries.
#include <gdk-pixbuf/gdk-pixbuf.h>
#include <librsvg/rsvg.h>
#include <stdio.h>
#include <stdlib.h>

static void draw_svg(cairo_t *cr, const char *path, double size) {
    RsvgHandle *svg = rsvg_handle_new_from_file(path, NULL);
    if (!svg) return;
    RsvgRectangle box = { 0, 0, size, size };
    rsvg_handle_render_document(svg, cr, &box, NULL);
    g_object_unref(svg);
}

static void draw_bitmap(cairo_t *cr, const char *path, double size) {
    GdkPixbuf *file = gdk_pixbuf_new_from_file(path, NULL);
    if (!file) return;
    double w = gdk_pixbuf_get_width(file), h = gdk_pixbuf_get_height(file);
    double scale = size / (w > h ? w : h);
    GdkPixbuf *pix = gdk_pixbuf_add_alpha(file, FALSE, 0, 0, 0);
    g_object_unref(file);
    if (!pix) return;
    cairo_surface_t *image = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, (int)w, (int)h);
    if (cairo_surface_status(image) == CAIRO_STATUS_SUCCESS) {
        // Cairo wants native-endian ARGB with multiplied alpha.
        cairo_surface_flush(image);
        for (int y = 0; y < (int)h; y++) {
            const guint8 *from = gdk_pixbuf_read_pixels(pix) + (size_t)y * (size_t)gdk_pixbuf_get_rowstride(pix);
            guint32 *to = (guint32 *)(void *)(cairo_image_surface_get_data(image) + (size_t)y * (size_t)cairo_image_surface_get_stride(image));
            for (int x = 0; x < (int)w; x++, from += 4) {
                guint32 a = from[3];
                to[x] = a << 24 | (from[0] * a / 255) << 16 | (from[1] * a / 255) << 8 | (from[2] * a / 255);
            }
        }
        cairo_surface_mark_dirty(image);
        cairo_translate(cr, (size - w * scale) / 2, (size - h * scale) / 2);
        cairo_scale(cr, scale, scale);
        cairo_set_source_surface(cr, image, 0, 0);
        cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_BEST);
        cairo_paint(cr);
    }
    cairo_surface_destroy(image);
    g_object_unref(pix);
}

int main(int argc, char **argv) {
    int size = argc > 1 ? atoi(argv[1]) : 0;
    if (size < 1 || size > 512) { fprintf(stderr, "usage: render-icons SIZE FILE...\n"); return 2; }
    for (int i = 2; i < argc; i++) {
        cairo_surface_t *out = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, size, size);
        cairo_t *cr = cairo_create(out);
        const char *dot = strrchr(argv[i], '.');
        if (dot && (!strcmp(dot, ".svg") || !strcmp(dot, ".svgz"))) draw_svg(cr, argv[i], size);
        else draw_bitmap(cr, argv[i], size);
        cairo_destroy(cr);
        cairo_surface_flush(out);
        const unsigned char *data = cairo_image_surface_get_data(out);
        int stride = cairo_image_surface_get_stride(out);
        for (int y = 0; y < size; y++) {
            const guint32 *row = (const guint32 *)(const void *)(data + (size_t)y * (size_t)stride);
            for (int x = 0; x < size; x++) {
                guint32 a = row[x] >> 24;
                unsigned char px[4] = { 0, 0, 0, (unsigned char)a };
                for (int c = 0; a && c < 3; c++) {
                    guint32 v = (row[x] >> (16 - 8 * c) & 255u) * 255u / a;
                    px[c] = (unsigned char)(v > 255u ? 255u : v);
                }
                fwrite(px, 1, 4, stdout);
            }
        }
        cairo_surface_destroy(out);
    }
    return fflush(stdout) == 0 ? 0 : 1;
}
