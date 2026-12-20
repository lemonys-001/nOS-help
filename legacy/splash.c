#include <stdint.h>
#include "gfx.h"
#include "splash.h"

static void draw_logo(int cx, int cy) {
    /* A crisp, pixel-built citrus mark; deliberately no external bitmap assets. */
    for (int y = -34; y <= 34; y++) {
        for (int x = -34; x <= 34; x++) {
            int d = x * x + y * y;
            if (d <= 34 * 34) {
                uint32_t color = (d > 27 * 27) ? 0xB7E36B : 0xFFD84D;
                if (x > 3 && y < -4) color = 0xFFF08A;
                gfx_put_pixel(cx + x, cy + y, color);
            }
        }
    }
    /* Leaf and small stem. */
    gfx_fill_rect(cx + 3, cy - 41, 7, 9, 0x357A38);
    gfx_fill_rect(cx + 8, cy - 45, 17, 6, 0x52A447);
    gfx_fill_rect(cx + 20, cy - 43, 8, 4, 0x52A447);
}

void splash_show(void) {
    uint32_t width = gfx_width();
    uint32_t height = gfx_height();
    if (width == 0 || height == 0) return;

    /* Native framebuffer gradient and simple geometric brand mark. */
    for (uint32_t y = 0; y < height; y++) {
        uint32_t t = (y * 36U) / height;
        uint32_t r = 6U + t / 5U;
        uint32_t g = 34U + t;
        uint32_t b = 76U + t * 2U;
        gfx_fill_rect(0, (int)y, (int)width, 1, (r << 16) | (g << 8) | b);
    }

    int center_x = (int)width / 2;
    int center_y = (int)height / 2;
    draw_logo(center_x, center_y - 82);

    gfx_draw_string(center_x - 42, center_y - 28, "NOS", 0xFFFFFF);
    gfx_draw_string(center_x - 93, center_y + 6, "NATIVE DESKTOP", 0xCFE7FF);
    gfx_draw_string(center_x - 107, center_y + 42, "STARTING KERNEL...", 0xFFFFFF);
    gfx_fill_rect(center_x - 64, center_y + 64, 12, 5, 0xFFD84D);
    gfx_fill_rect(center_x - 42, center_y + 64, 12, 5, 0xFFD84D);
    gfx_fill_rect(center_x - 20, center_y + 64, 12, 5, 0xFFD84D);
    gfx_fill_rect(center_x + 2, center_y + 64, 12, 5, 0xFFD84D);
    gfx_swap();

    /* Brief pause so the splash is actually visible before the desktop task starts. */
    for (volatile uint32_t wait = 0; wait < 18000000U; wait++) { }
}
