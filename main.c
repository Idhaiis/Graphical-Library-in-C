#include "platform.h"
#include "gfx.h"

int main(void) {
    GfxCanvas canvas = {0};

    if (!platform_init("My GFX Library", 800, 600, &canvas)) {
        return 1;
    }

    while (platform_poll_events()) {
        // 1. Ekranı siyaha temizle
        gfx_clear(&canvas, 0x00000000);

        // 2. Kendi çizim testin (ortaya kırmızı bir piksel)
        gfx_draw_pixel(&canvas, 400, 300, 0x00FF0000);

        // 3. Ekrana bas
        platform_present(&canvas);
    }

    platform_shutdown();
    return 0;
}
