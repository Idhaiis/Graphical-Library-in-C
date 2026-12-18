#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdbool.h>
#include "gfx.h"

// Pencereyi açar ve framebuffer belleğini hazırlar
bool platform_init(const char* title, int width, int height, GfxCanvas* out_canvas);

// İşletim sistemi mesajlarını (kapatma, klavye vb.) işler. Kapatılırsa false döner.
bool platform_poll_events(void);

// canvas->pixels dizisini pencereye basar
void platform_present(const GfxCanvas* canvas);

// Kaynakları (DC, bellek) temizler
void platform_shutdown(void);

#endif // PLATFORM_H
