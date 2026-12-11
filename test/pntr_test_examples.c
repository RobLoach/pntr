/**
 * Renders every example in examples/ and compares it, pixel for pixel, with the screenshot
 * committed next to it.
 *
 * The screenshots are what README.md and the documentation show, and nothing used to check
 * them, so three of them quietly drifted from what the code draws. This includes the example
 * headers directly rather than building the examples, and catches each image where the
 * example saves it, so nothing is written to disk.
 *
 * The comparison is exact, so it only holds for the configuration the screenshots are made
 * with: the defines below, which match examples/pntr_examples.c, and no floating point
 * contraction (test/CMakeLists.txt passes -ffp-contract=off). It runs from examples/, where
 * the examples find resources/ and the screenshots are, which is where ctest runs it.
 */

#include <stdio.h>

#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_ENABLE_TTF
#define PNTR_ENABLE_UTF8
#define PNTR_ENABLE_VARGS

#define PNTR_IMPLEMENTATION
#include "../pntr.h"

/**
 * A copy of the image the running example last tried to save.
 */
static pntr_image* pntr_test_examples_rendered = NULL;

/**
 * Stands in for pntr_save_image() inside the examples, keeping a copy of the image instead.
 */
static bool pntr_test_examples_capture(pntr_image* image, const char* fileName) {
    (void)fileName;
    pntr_unload_image(pntr_test_examples_rendered);
    pntr_test_examples_rendered = pntr_image_copy(image);
    return pntr_test_examples_rendered != NULL;
}

#define pntr_save_image(image, fileName) pntr_test_examples_capture((image), (fileName))

// The examples are written to be read, not to pass this suite's strictest warnings.
#if defined(__GNUC__) || defined(__clang__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wconversion"
    #pragma GCC diagnostic ignored "-Wfloat-conversion"
    #pragma GCC diagnostic ignored "-Wsign-conversion"
    #pragma GCC diagnostic ignored "-Wunused-variable"
#endif

#include "../examples/pntr_examples_alphamask.h"
#include "../examples/pntr_examples_fonts.h"
#include "../examples/pntr_examples_image.h"
#include "../examples/pntr_examples_resize.h"
#include "../examples/pntr_examples_rotate.h"
#include "../examples/pntr_examples_shapes.h"
#include "../examples/pntr_examples_sprite.h"
#include "../examples/pntr_examples_thick.h"

#if defined(__GNUC__) || defined(__clang__)
    #pragma GCC diagnostic pop
#endif

/**
 * Runs one example and compares what it drew with its committed screenshot.
 *
 * @return true when every pixel matches.
 */
static bool pntr_test_example(void (*example)(void), const char* fileName) {
    bool passed = false;
    pntr_image* expected = NULL;

    pntr_unload_image(pntr_test_examples_rendered);
    pntr_test_examples_rendered = NULL;
    example();
    pntr_image* actual = pntr_test_examples_rendered;
    pntr_test_examples_rendered = NULL;

    if (actual == NULL) {
        printf("FAIL %s: the example saved no image (%s)\n", fileName, pntr_get_error() ? pntr_get_error() : "no error");
        goto done;
    }

    expected = pntr_load_image(fileName);
    if (expected == NULL) {
        printf("FAIL %s: could not load the committed screenshot (%s)\n", fileName, pntr_get_error() ? pntr_get_error() : "no error");
        goto done;
    }

    if (actual->width != expected->width || actual->height != expected->height) {
        printf("FAIL %s: rendered %dx%d, the screenshot is %dx%d\n", fileName,
            actual->width, actual->height, expected->width, expected->height);
        goto done;
    }

    int differing = 0;
    int firstX = 0;
    int firstY = 0;
    for (int y = 0; y < actual->height; y++) {
        for (int x = 0; x < actual->width; x++) {
            if (PNTR_PIXEL(actual, x, y).value != PNTR_PIXEL(expected, x, y).value) {
                if (differing == 0) {
                    firstX = x;
                    firstY = y;
                }
                differing++;
            }
        }
    }

    if (differing > 0) {
        pntr_color a = PNTR_PIXEL(actual, firstX, firstY);
        pntr_color e = PNTR_PIXEL(expected, firstX, firstY);
        printf("FAIL %s: %d of %d pixels differ. The first is at %d, %d: rendered rgba(%d, %d, %d, %d), the screenshot has rgba(%d, %d, %d, %d)\n",
            fileName, differing, actual->width * actual->height, firstX, firstY,
            a.rgba.r, a.rgba.g, a.rgba.b, a.rgba.a, e.rgba.r, e.rgba.g, e.rgba.b, e.rgba.a);
        goto done;
    }

    printf("PASS %s\n", fileName);
    passed = true;

done:
    pntr_unload_image(actual);
    pntr_unload_image(expected);
    return passed;
}

int main(void) {
    int failed = 0;
    failed += !pntr_test_example(pntr_examples_alphamask, "pntr_examples_alphamask.png");
    failed += !pntr_test_example(pntr_examples_fonts, "pntr_examples_fonts.png");
    failed += !pntr_test_example(pntr_examples_image, "pntr_examples_image.png");
    failed += !pntr_test_example(pntr_examples_resize, "pntr_examples_resize.png");
    failed += !pntr_test_example(pntr_examples_rotate, "pntr_examples_rotate.png");
    failed += !pntr_test_example(pntr_examples_shapes, "pntr_examples_shapes.png");
    failed += !pntr_test_example(pntr_examples_sprite, "pntr_examples_sprite.png");
    failed += !pntr_test_example(pntr_examples_thick, "pntr_examples_thick.png");

    if (failed > 0) {
        printf("\n%d example screenshot(s) no longer match what the examples draw. If the change is\n"
            "intended, regenerate them and commit the ones that changed:\n\n"
            "    cmake -B build -DPNTR_BUILD_EXAMPLES=true\n"
            "    cmake --build build --target pntr_examples_output\n"
            "    cp build/examples/pntr_examples_*.png examples/\n", failed);
        return 1;
    }

    return 0;
}
