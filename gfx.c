#include "gfx.h"

void gfx_clear(GfxCanvas* canvas, uint32_t color) {
    int total = canvas->width * canvas->height;
    for (int i = 0; i < total; i++) {
        canvas->pixels[i] = color;
    }
}

void gfx_draw_pixel(GfxCanvas* canvas, int x, int y, uint32_t color) {
    // Sınır kontrolü (clipping) — ekran dışına yazıp RAM'i bozmamak için
    if (x < 0 || x >= canvas->width || y < 0 || y >= canvas->height) {
        return;
    }
    canvas->pixels[y * canvas->width + x] = color;
}
