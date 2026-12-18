#ifndef GFX_H
#define GFX_H

#include <stdint.h>

// Ekran/tuval bilgilerini tek bir struct içinde topluyoruz
typedef struct {
    int width;
    int height;
    uint32_t* pixels; // RAM'deki framebuffer adresi
} GfxCanvas;

// Kendi yazacağın fonksiyonların imzaları
void gfx_clear(GfxCanvas* canvas, uint32_t color);
void gfx_draw_pixel(GfxCanvas* canvas, int x, int y, uint32_t color);

// İleride ekleyeceklerin:
// void gfx_draw_line(GfxCanvas* canvas, int x0, int y0, int x1, int y1, uint32_t color);
// void gfx_draw_rect(GfxCanvas* canvas, int x, int y, int w, int h, uint32_t color);
// void gfx_draw_circle(GfxCanvas* canvas, int cx, int cy, int r, uint32_t color);

#endif // GFX_H
