#include "platform.h"
#include <windows.h>
#include <stdlib.h>

// Dosyaya özel (private) global durum değişkenleri
static HWND g_hwnd = NULL;
static HDC g_hdc = NULL;
static BITMAPINFO g_bmi = {0};
static bool g_running = false;
static uint32_t* g_framebuffer = NULL;

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CLOSE:
        case WM_DESTROY:
            g_running = false;
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}

bool platform_init(const char* title, int width, int height, GfxCanvas* out_canvas) {
    HINSTANCE hInstance = GetModuleHandle(NULL);

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "MyGfxWindowClass";
    if (!RegisterClass(&wc)) {
        return false;
    }

    g_hwnd = CreateWindowEx(
        0,
        "MyGfxWindowClass",
        title,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        width, height,
        NULL, NULL, hInstance, NULL
    );
    if (!g_hwnd) {
        return false;
    }

    g_framebuffer = (uint32_t*)calloc((size_t)(width * height), sizeof(uint32_t));
    if (!g_framebuffer) {
        return false;
    }

    g_bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    g_bmi.bmiHeader.biWidth = width;
    g_bmi.bmiHeader.biHeight = -height; // Sol üst köşe (0, 0) olsun
    g_bmi.bmiHeader.biPlanes = 1;
    g_bmi.bmiHeader.biBitCount = 32;
    g_bmi.bmiHeader.biCompression = BI_RGB;

    g_hdc = GetDC(g_hwnd);
    g_running = true;

    // Dışarıya (gfx kütüphanesine) tuvali teslim et
    out_canvas->width = width;
    out_canvas->height = height;
    out_canvas->pixels = g_framebuffer;

    return true;
}

bool platform_poll_events(void) {
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return g_running;
}

void platform_present(const GfxCanvas* canvas) {
    StretchDIBits(
        g_hdc,
        0, 0, canvas->width, canvas->height,
        0, 0, canvas->width, canvas->height,
        canvas->pixels,
        &g_bmi,
        DIB_RGB_COLORS,
        SRCCOPY
    );
}

void platform_shutdown(void) {
    if (g_hwnd && g_hdc) {
        ReleaseDC(g_hwnd, g_hdc);
    }
    free(g_framebuffer);
    g_framebuffer = NULL;
}
