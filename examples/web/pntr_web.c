/**
 * pntr_web: Draws an image with pntr, for index.html to put on a canvas.
 *
 * PNTR_API is EMSCRIPTEN_KEEPALIVE here, so the pntr functions index.html uses, like
 * pntr_image_get_data() and pntr_unload_image(), are exported along with pntr_web_draw().
 */
#include <emscripten.h>

#define PNTR_API EMSCRIPTEN_KEEPALIVE
#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_IMPLEMENTATION
#include "pntr.h"

/**
 * Draws a new image of the given size. Unload it with pntr_unload_image().
 */
EMSCRIPTEN_KEEPALIVE pntr_image* pntr_web_draw(int width, int height) {
    pntr_image* image = pntr_gen_image_color(width, height, PNTR_RAYWHITE);
    if (image == NULL) {
        return NULL;
    }

    pntr_draw_rectangle_fill(image, 10, 10, width / 2, height / 2, PNTR_BLUE);
    pntr_draw_circle_fill(image, width * 2 / 3, height / 2, height / 4, PNTR_RED);

    pntr_font* font = pntr_load_font_default();
    pntr_draw_text(image, font, "Hello from pntr", 10, height - 20, PNTR_BLACK);
    pntr_unload_font(font);

    return image;
}
