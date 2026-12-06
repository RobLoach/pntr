#define UNIT_TEST_PREFIX ""
#define UNIT_STATIC
#include "unit.h"

#include <stdlib.h> // malloc()

// Count what pntr allocates, which includes MicroTCL's memory, through pntr_load_memory().
static int test_allocations = 0;
static void* test_malloc(size_t size) {
    test_allocations++;
    return malloc(size);
}
#define PNTR_MALLOC(size) test_malloc(size)

#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_ENABLE_TTF
#define PNTR_IMPLEMENTATION
#include "../pntr.h"

#include "../extensions/pntr_tcl.h"

// Capture what `puts` writes.
static char test_output[64];
static size_t test_output_length = 0;
static void test_puts(pntr_tcl* tcl, const char* text, size_t length) {
    (void)tcl;
    for (size_t i = 0; i < length && test_output_length + 1 < sizeof(test_output); i++) {
        test_output[test_output_length++] = text[i];
    }
    test_output[test_output_length] = '\0';
}

#define PNTR_TCL_PUTS(tcl, text, length) test_puts((tcl), (text), (length))
#define PNTR_TCL_IMPLEMENTATION
#include "../extensions/pntr_tcl.h"

/**
 * Creates an interpreter for a test, with a fresh 32x16 black image.
 */
static pntr_tcl* test_tcl(void) {
    pntr_tcl* tcl = pntr_load_tcl(pntr_gen_image_color(32, 16, PNTR_BLACK));
    TCL_SetOutput(tcl->tcl, NULL, NULL);
    return tcl;
}

static void test_unload(pntr_tcl* tcl) {
    pntr_unload_image(tcl->image);
    pntr_unload_tcl(tcl);
}

/**
 * A command added by the application, which gets the pntr_tcl back.
 */
static TCL_Result test_width(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)argc;
    (void)argv;
    (void)userdata;
    return TCL_SetResultInt(tcl, pntr_tcl_get(tcl)->image->width);
}

MODULE(pntr_tcl, {
    IT("pntr_load_tcl(), pntr_unload_tcl()", {
        pntr_tcl* tcl = test_tcl();
        NEQUALS(tcl, NULL);
        NEQUALS(tcl->tcl, NULL);
        EQUALS(pntr_tcl_get(tcl->tcl), tcl);
        test_unload(tcl);
        pntr_unload_tcl(NULL);
    });

    IT("pntr_tcl_eval(), pntr_tcl_error()", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl, "set x [expr {6 * 7}]"), true);
        STREQUALS(pntr_tcl_error(tcl), "42");
        EQUALS(pntr_tcl_eval(tcl, "nope"), false);
        STREQUALS(pntr_tcl_error(tcl), "invalid command name \"nope\"");
        EQUALS(pntr_tcl_eval(tcl, "set a 1\nrect 1 2 x 4 red"), false);
        STREQUALS(pntr_tcl_error(tcl), "line 2: expected integer but got \"x\"");
        EQUALS(pntr_tcl_eval(tcl, "rect 1 2"), false);
        STREQUALS(pntr_tcl_error(tcl), "wrong # args: should be \"rect x y width height color ?thickness?\"");
        EQUALS(pntr_tcl_eval(tcl, "pixel 0 0 nocolor"), false);
        STREQUALS(pntr_tcl_error(tcl), "expected a color like red or #ff0000 but got \"nocolor\"");
        EQUALS(pntr_tcl_eval(tcl, "fillrect 0 0 4 4 #12345"), false);
        test_unload(tcl);
    });

    IT("drawing commands", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl,
            "clear #102030\n"
            "pixel 1 1 red\n"
            "fillrect 4 4 2 2 #00ff0080\n"
            "rect 10 0 6 6 white 2\n"
            "line 0 15 31 15 blue 1\n"
            "circle 24 8 3 yellow\n"
            "fillcircle 24 8 1 orange\n"
            "polyline pink 20 1 30 1 30 4\n"
            "arc 8 8 4 0 180 purple\n"), true);
        EQUALS(pntr_image_get_color(tcl->image, 0, 2).value, pntr_new_color(0x10, 0x20, 0x30, 255).value);
        EQUALS(pntr_image_get_color(tcl->image, 1, 1).value, PNTR_RED.value);
        EQUALS(pntr_image_get_color(tcl->image, 11, 1).value, PNTR_WHITE.value);
        EQUALS(pntr_image_get_color(tcl->image, 5, 15).value, PNTR_BLUE.value);
        EQUALS(pntr_image_get_color(tcl->image, 24, 8).value, PNTR_ORANGE.value);
        EQUALS(pntr_image_get_color(tcl->image, 30, 3).value, PNTR_PINK.value);

        // The arc goes from its start, through the bottom, to its end.
        EQUALS(pntr_image_get_color(tcl->image, 12, 8).value, PNTR_PURPLE.value);
        EQUALS(pntr_image_get_color(tcl->image, 8, 12).value, PNTR_PURPLE.value);
        EQUALS(pntr_image_get_color(tcl->image, 4, 8).value, PNTR_PURPLE.value);

        // The green rectangle is blended, as it's half transparent.
        pntr_color blended = pntr_image_get_color(tcl->image, 4, 4);
        GREATER(blended.rgba.g, 0x20);
        LESSER(blended.rgba.g, 0xff);

        // Huge values are clamped, rather than overflowing.
        EQUALS(pntr_tcl_eval(tcl, "arc 0 0 1e30 0 90 purple; arc 1000000000 -1000000000 100 0 360 purple 3"), true);
        test_unload(tcl);
    });

    IT("shapes", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl,
            "size 64 32\n"
            "filltriangle 0 0 10 0 0 10 red\n"
            "triangle 12 0 22 0 12 10 white 1\n"
            "fillpolygon green 24 0 34 0 34 10 24 10\n"
            "polygon blue 2 36 0 46 0 46 10\n"
            "fillellipse 8 20 6 4 yellow\n"
            "ellipse 24 20 6 4 orange\n"
            "fillroundrect 34 14 12 12 3 purple\n"
            "roundrect 48 14 12 12 3 pink\n"
            "gradient 48 0 16 12 black white black white\n"), true);
        EQUALS(pntr_image_get_color(tcl->image, 2, 2).value, PNTR_RED.value);
        EQUALS(pntr_image_get_color(tcl->image, 16, 0).value, PNTR_WHITE.value);
        EQUALS(pntr_image_get_color(tcl->image, 29, 5).value, PNTR_GREEN.value);
        EQUALS(pntr_image_get_color(tcl->image, 8, 20).value, PNTR_YELLOW.value);
        EQUALS(pntr_image_get_color(tcl->image, 30, 20).value, PNTR_ORANGE.value);
        EQUALS(pntr_image_get_color(tcl->image, 40, 20).value, PNTR_PURPLE.value);
        EQUALS(pntr_image_get_color(tcl->image, 54, 14).value, PNTR_PINK.value);
        LESSER(pntr_image_get_color(tcl->image, 48, 6).rgba.r, 40);
        GREATER(pntr_image_get_color(tcl->image, 63, 6).rgba.r, 200);

        EQUALS(pntr_tcl_eval(tcl, "polygon blue 0 0 1 1"), false);
        STREQUALS(pntr_tcl_error(tcl), "wrong # args: should be \"polygon color ?thickness? x1 y1 x2 y2 x3 y3 ...\"");
        EQUALS(pntr_tcl_eval(tcl, "fillpolygon red 0 0 1 1 2 2 3"), false);
        test_unload(tcl);
    });

    IT("text, font", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl, "text 2 2 white Hi"), true);
        int white = 0;
        for (int y = 0; y < tcl->image->height; y++) {
            for (int x = 0; x < tcl->image->width; x++) {
                white += (pntr_image_get_color(tcl->image, x, y).value == PNTR_WHITE.value) ? 1 : 0;
            }
        }
        GREATER(white, 10);

        EQUALS(pntr_tcl_eval(tcl, "font resources/tuffy.ttf 20; text 0 0 white Hi"), true);
        NEQUALS(tcl->font, NULL);
        EQUALS(tcl->font, tcl->loadedFont);
        EQUALS(pntr_tcl_eval(tcl, "font resources/font.png { abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,!?-+/}"), true);
        NEQUALS(tcl->font, NULL);
        EQUALS(pntr_tcl_eval(tcl, "font default"), true);
        EQUALS(tcl->font, NULL);
        EQUALS(pntr_tcl_eval(tcl, "font missing.ttf"), false);
        STREQUALS(pntr_tcl_error(tcl), "couldn't load \"missing.ttf\", which needs PNTR_ENABLE_TTF");
        EQUALS(pntr_tcl_eval(tcl, "font resources/font.png"), false);
        test_unload(tcl);
    });

    IT("size", {
        pntr_tcl* tcl = test_tcl();
        pntr_image* image = tcl->image;
        EQUALS(pntr_tcl_eval(tcl, "size"), true);
        STREQUALS(pntr_tcl_error(tcl), "32 16");
        EQUALS(pntr_tcl_eval(tcl, "pixel 0 0 red; size 40 20; assert pixel 39 19 #00000000; size 50 30 white; assert pixel 49 29 white; size 8 4; size"), true);
        STREQUALS(pntr_tcl_error(tcl), "8 4");

        // The image is resized in place, keeping the pixels at the top left.
        EQUALS(tcl->image, image);
        EQUALS(pntr_image_get_color(image, 0, 0).value, PNTR_RED.value);
        EQUALS(pntr_tcl_eval(tcl, "size 0 10"), false);
        STREQUALS(pntr_tcl_error(tcl), "width and height must be positive");
        test_unload(tcl);
    });

    IT("assert", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl, "pixel 2 3 #ff0000; assert pixel 2 3 #ff0000; assert pixel 2 3 #fe0101 1; assert {1 + 1 == 2}"), true);
        EQUALS(pntr_tcl_eval(tcl, "pixel 2 3"), true);
        STREQUALS(pntr_tcl_error(tcl), "#ff0000ff");
        EQUALS(pntr_tcl_eval(tcl, "pixel 0 0"), true);
        STREQUALS(pntr_tcl_error(tcl), "#000000ff");
        EQUALS(pntr_tcl_eval(tcl, "pixel 999 999"), true);
        STREQUALS(pntr_tcl_error(tcl), "#00000000");
        EQUALS(pntr_tcl_eval(tcl, "assert pixel 2 3 white"), false);
        STREQUALS(pntr_tcl_error(tcl), "pixel 2 3 is #ff0000ff, not white");
        EQUALS(pntr_tcl_eval(tcl, "assert pixel 40 3 white"), false);
        STREQUALS(pntr_tcl_error(tcl), "40 3 is outside of the 32x16 image");
        EQUALS(pntr_tcl_eval(tcl, "assert {[size] eq \"1 2\"}"), false);
        STREQUALS(pntr_tcl_error(tcl), "assertion failed: [size] eq \"1 2\"");
        EQUALS(pntr_tcl_eval(tcl, "assert {0} {should be true}"), false);
        STREQUALS(pntr_tcl_error(tcl), "should be true");
        test_unload(tcl);
    });

    IT("screenshot, assert image, ignore", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl, "pixel 0 0 red; screenshot pntr_tcl_test.png; screenshot pntr_tcl_test_2x.png 2; assert image pntr_tcl_test.png"), true);
        pntr_image* scaled = pntr_load_image("pntr_tcl_test_2x.png");
        NEQUALS(scaled, NULL);
        EQUALS(scaled->width, 64);
        pntr_unload_image(scaled);

        // Two pixels differ, and the diff shows them.
        EQUALS(pntr_tcl_eval(tcl, "pixel 0 0 blue; pixel 1 0 white; assert image pntr_tcl_test.png 0 pntr_tcl_test_diff.png"), false);
        STREQUALS(pntr_tcl_error(tcl), "2 pixels differ from \"pntr_tcl_test.png\"");
        pntr_image* diff = pntr_load_image("pntr_tcl_test_diff.png");
        NEQUALS(diff, NULL);
        EQUALS(pntr_image_get_color(diff, 1, 0).value, PNTR_MAGENTA.value);
        pntr_unload_image(diff);

        // Ignored areas don't count.
        EQUALS(pntr_tcl_eval(tcl, "ignore 0 0 2 1; assert image pntr_tcl_test.png; ignore none"), true);
        EQUALS(tcl->ignoredCount, 0);
        EQUALS(pntr_tcl_eval(tcl, "assert image pntr_tcl_test_missing.png"), false);
        STREQUALS(pntr_tcl_error(tcl), "couldn't load \"pntr_tcl_test_missing.png\"");

        // With update, the image is saved as the reference instead.
        tcl->update = true;
        EQUALS(pntr_tcl_eval(tcl, "assert image pntr_tcl_test.png"), true);
        tcl->update = false;
        EQUALS(pntr_tcl_eval(tcl, "assert image pntr_tcl_test.png"), true);
        test_unload(tcl);
        remove("pntr_tcl_test.png");
        remove("pntr_tcl_test_2x.png");
        remove("pntr_tcl_test_diff.png");
    });

    IT("ascii", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval(tcl, "clear white; fillrect 0 0 16 16 black; ascii 8"), true);
        STREQUALS(pntr_tcl_error(tcl), "    $$$$\n    $$$$");
        test_unload(tcl);
    });

    IT("pntr_tcl_eval_file(), source", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(pntr_tcl_eval_file(tcl, "resources/script.tcl"), false);
        STREQUALS(pntr_tcl_error(tcl), "resources/script.tcl:6: invalid command name \"nope\"");
        EQUALS(pntr_image_get_color(tcl->image, 1, 1).value, PNTR_RED.value);
        EQUALS(tcl->fileName, NULL);

        // An error in a sourced file says where it is in that file.
        EQUALS(pntr_tcl_eval_file(tcl, "resources/script_sources_error.tcl"), false);
        STREQUALS(pntr_tcl_error(tcl), "resources/script_error.tcl:3: invalid command name \"nope\"");
        EQUALS(pntr_tcl_eval(tcl, "catch {source resources/script_error.tcl} message; set message"), true);
        STREQUALS(pntr_tcl_error(tcl), "resources/script_error.tcl:3: invalid command name \"nope\"");
        EQUALS(pntr_tcl_eval(tcl, "set a 1\nnope"), false);
        STREQUALS(pntr_tcl_error(tcl), "line 2: invalid command name \"nope\"");

        EQUALS(pntr_tcl_eval_file(tcl, "resources/missing.tcl"), false);
        STREQUALS(pntr_tcl_error(tcl), "couldn't read file \"resources/missing.tcl\"");
        test_unload(tcl);
    });

    IT("the application's own commands", {
        pntr_tcl* tcl = test_tcl();
        EQUALS(TCL_CreateCommand(tcl->tcl, "width", test_width, NULL, NULL), TCL_OK);
        EQUALS(pntr_tcl_eval(tcl, "expr {[width] * 2}"), true);
        STREQUALS(pntr_tcl_error(tcl), "64");
        test_unload(tcl);
    });

    IT("puts, through PNTR_TCL_PUTS", {
        pntr_tcl* tcl = pntr_load_tcl(pntr_gen_image_color(32, 16, PNTR_BLACK));
        EQUALS(pntr_tcl_eval(tcl, "lassign [size] w h; puts -nonewline [format \"%dx%d\" $w $h]; puts !"), true);
        STREQUALS(test_output, "32x16!\n");
        test_unload(tcl);
    });

    IT("MicroTCL's memory, through PNTR_MALLOC", {
        pntr_tcl* tcl = test_tcl();
        int before = test_allocations;
        EQUALS(TCL_Eval(tcl->tcl, "set s [string repeat abc 100]; string length $s"), TCL_OK);
        STREQUALS(TCL_GetResult(tcl->tcl), "300");
        EQUALS((test_allocations > before), true);
        test_unload(tcl);
    });

    IT("pntr_tcl_get_color(), pntr_tcl_get_int()", {
        pntr_tcl* tcl = test_tcl();
        pntr_color color;
        int value = 0;
        EQUALS(pntr_tcl_get_color(tcl->tcl, "#ff000080", &color), TCL_OK);
        EQUALS(color.value, pntr_new_color(255, 0, 0, 128).value);
        EQUALS(pntr_tcl_get_color(tcl->tcl, "skyblue", &color), TCL_OK);
        EQUALS(color.value, PNTR_SKYBLUE.value);
        EQUALS(pntr_tcl_get_int(tcl->tcl, "-12", &value), TCL_OK);
        EQUALS(value, -12);
        EQUALS(pntr_tcl_get_int(tcl->tcl, "5000000000", &value), TCL_ERROR);
        test_unload(tcl);
    });
})

int main(void) {
    UNIT_CREATE("pntr_tcl");
    UNIT_MODULE(pntr_tcl);
    return UNIT_RUN();
}
