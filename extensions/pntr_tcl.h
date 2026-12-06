#ifndef PNTR_TCL_H__
#define PNTR_TCL_H__

/**
 * @defgroup pntr_tcl pntr_tcl
 * @{
 *
 * @brief Draw, check and save pntr images with [Tcl](https://www.tcl-lang.org/) scripts, through
 * [MicroTCL](https://github.com/RobLoach/MicroTCL).
 *
 * Include pntr.h first, then pntr_tcl.h. In one source file, define `PNTR_TCL_IMPLEMENTATION`
 * before including it, which also adds MicroTCL's implementation.
 *
 * @code
 * #define PNTR_IMPLEMENTATION
 * #include "pntr.h"
 *
 * #define PNTR_TCL_IMPLEMENTATION
 * #include "extensions/pntr_tcl.h"
 *
 * pntr_image* image = pntr_gen_image_color(200, 200, PNTR_BLACK);
 * pntr_tcl* tcl = pntr_load_tcl(image);
 * if (!pntr_tcl_eval_file(tcl, "face.tcl")) {
 *     printf("%s\n", pntr_tcl_error(tcl)); // Like "face.tcl:3: invalid command name "nope""
 * }
 * pntr_unload_tcl(tcl);
 * @endcode
 *
 * @code
 * # face.tcl
 * clear #87ceeb
 * fillcircle 100 105 70 #ffd93b
 * foreach x {75 125} {
 *     fillcircle $x 85 9 black
 * }
 * arc 100 105 38 25 155 black 3
 * text 76 12 black "Hello!"
 * assert pixel 100 105 #ffd93b
 * assert {[size] eq "200 200"}
 * screenshot face.png
 * @endcode
 *
 * Along with the Tcl commands of MicroTCL, like `set`, `proc`, `foreach` and `expr`, the commands are:
 *
 * | Command | Description |
 * | --- | --- |
 * | `clear color` | Fill the image with a color. |
 * | `pixel x y ?color?` | Draw a pixel, or get its color, like `#e62937ff`. |
 * | `rect x y width height color ?thickness?` | Draw a rectangle outline. |
 * | `fillrect x y width height color` | Draw a filled rectangle. |
 * | `roundrect x y width height radius color ?thickness?` | Draw a rounded rectangle outline. |
 * | `fillroundrect x y width height radius color` | Draw a filled rounded rectangle. |
 * | `line x1 y1 x2 y2 color ?thickness?` | Draw a line. |
 * | `polyline color ?thickness? x1 y1 x2 y2 ...` | Draw connected lines. |
 * | `triangle x1 y1 x2 y2 x3 y3 color ?thickness?` | Draw a triangle outline. |
 * | `filltriangle x1 y1 x2 y2 x3 y3 color` | Draw a filled triangle. |
 * | `polygon color ?thickness? x1 y1 x2 y2 x3 y3 ...` | Draw a polygon outline. |
 * | `fillpolygon color x1 y1 x2 y2 x3 y3 ...` | Draw a filled polygon. |
 * | `circle x y radius color` | Draw a circle outline. |
 * | `fillcircle x y radius color` | Draw a filled circle. |
 * | `ellipse x y radiusX radiusY color ?thickness?` | Draw an ellipse outline. |
 * | `fillellipse x y radiusX radiusY color` | Draw a filled ellipse. |
 * | `arc x y radius start end color ?thickness?` | Draw an arc, in degrees clockwise from the right. |
 * | `gradient x y width height topLeft topRight bottomLeft bottomRight` | Draw a rectangle blending between its corner colors. |
 * | `text x y color text` | Draw text with pntr_tcl::font, or the default font. |
 * | `font file ?size?`, `font file characters`, `font default` | Use a TTF font, a BMFont image with its characters, or the default font. |
 * | `image file x y` | Draw an image file. |
 * | `size ?width height ?color??` | Get the image's size as "width height", or resize the canvas, keeping the image at the top left. |
 * | `screenshot file ?scale?` | Save the image, optionally scaled up. |
 * | `ascii ?columns?` | Get the image as ASCII art. |
 * | `assert expression ?message?` | Fail unless the expression is true. |
 * | `assert image file ?tolerance? ?diff?` | Fail unless the image matches the file, optionally saving a diff. |
 * | `assert pixel x y color ?tolerance?` | Fail unless the pixel is the color. |
 * | `ignore x y width height`, `ignore none` | Have `assert image` ignore an area, like a clock, or stop ignoring them. |
 * | `source file` | Run another script, relative to the one running. |
 * | `puts ?-nonewline? text` | Print text, through PNTR_TCL_PUTS. |
 *
 * Colors are names like `red`, or hex like `#ff0000` and `#ff000080`. The tolerance is how far
 * each color channel may be from the expected one. With pntr_tcl::update set, `assert image`
 * saves the image to the file rather than comparing with it, which updates reference images.
 *
 * Add your own commands to pntr_tcl::tcl with TCL_CreateCommand(), and get the pntr_tcl back
 * in them with pntr_tcl_get().
 *
 * Configuration:
 * - PNTR_TCL_IMPLEMENTATION: Define in one source file to add the implementation.
 * - PNTR_TCL_MICROTCL_H: The path to MicroTCL.h. Defaults to the one in pntr's external directory.
 * - PNTR_TCL_NO_MICROTCL_IMPLEMENTATION: Don't add MicroTCL's implementation, when it's elsewhere.
 *   Otherwise, MicroTCL's memory goes through pntr_load_memory(), pntr_unload_memory() and
 *   pntr_memory_copy(), unless MICROTCL_MALLOC, MICROTCL_FREE or MICROTCL_MEMCPY say otherwise.
 * - PNTR_TCL_MAX_IGNORED: The most areas that `assert image` can ignore. Defaults to 16.
 * - PNTR_TCL_PUTS(tcl, text, length): Where `puts` writes, given the pntr_tcl. Defaults to stdout,
 *   or nowhere with PNTR_NO_STDIO.
 *
 * @see https://github.com/RobLoach/MicroTCL
 */

#ifndef PNTR_TCL_MICROTCL_H
    /**
     * The path to MicroTCL.h, which defaults to the one in pntr's external directory.
     */
    #define PNTR_TCL_MICROTCL_H "../external/MicroTCL.h"
#endif
#include PNTR_TCL_MICROTCL_H

#ifndef PNTR_TCL_MAX_IGNORED
    /**
     * The most areas that `assert image` can be told to ignore.
     */
    #define PNTR_TCL_MAX_IGNORED 16
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A Tcl interpreter with commands that draw on, check and save an image.
 *
 * @see pntr_load_tcl()
 */
typedef struct pntr_tcl {
    TCL* tcl; /**< The interpreter, to evaluate with or add commands to. Its user data is this pntr_tcl. */
    pntr_image* image; /**< The image that the commands draw on and check. */
    pntr_font* font; /**< The font for the text command. When NULL, the default font is used. */
    void* userData; /**< Custom data, for the application's own commands. */
    bool update; /**< When true, `assert image` saves the image rather than comparing with it. */
    const char* fileName; /**< The file being run, which `source` is relative to, or NULL. */
    pntr_font* defaultFont; /**< The default font, once loaded for the text command. */
    pntr_font* loadedFont; /**< The font loaded by the font command, which is unloaded with the interpreter. */
    pntr_rectangle ignored[PNTR_TCL_MAX_IGNORED]; /**< The areas that `assert image` ignores. */
    int ignoredCount; /**< How many areas `assert image` ignores. */
    char* located; /**< The last error that was given a location, so a `source` error isn't given two. */
    char* error; /**< The last error, with where it is, from pntr_tcl_error(). */
} pntr_tcl;

/**
 * Creates a Tcl interpreter with the commands that draw on and check the image.
 *
 * @param image The image to draw on and check. Can be changed later through pntr_tcl::image.
 *
 * @return The new interpreter, or NULL on failure. Unload it with pntr_unload_tcl().
 */
PNTR_API pntr_tcl* pntr_load_tcl(pntr_image* image);

/**
 * Unloads an interpreter. The image is not unloaded.
 *
 * @param tcl The interpreter to unload.
 */
PNTR_API void pntr_unload_tcl(pntr_tcl* tcl);

/**
 * Evaluates a script.
 *
 * @param tcl The interpreter.
 * @param script The script.
 *
 * @return True on success. On failure, pntr_tcl_error() says what failed, and where.
 */
PNTR_API bool pntr_tcl_eval(pntr_tcl* tcl, const char* script);

/**
 * Loads and evaluates a script file. Scripts that it runs with `source` are relative to it.
 *
 * @param tcl The interpreter.
 * @param fileName The file to run.
 *
 * @return True on success. On failure, pntr_tcl_error() says what failed, and where.
 */
PNTR_API bool pntr_tcl_eval_file(pntr_tcl* tcl, const char* fileName);

/**
 * Gets the last error, with where it is, like `face.tcl:3: invalid command name "nope"`.
 *
 * @param tcl The interpreter.
 *
 * @return The error, or the result of the last evaluation if it succeeded.
 */
PNTR_API const char* pntr_tcl_error(pntr_tcl* tcl);

/**
 * Gets the pntr_tcl of an interpreter, from within a command added to it.
 *
 * @param tcl The interpreter, as passed to the command.
 *
 * @return The pntr_tcl.
 */
PNTR_API pntr_tcl* pntr_tcl_get(TCL* tcl);

/**
 * Parses a color, like "red", "#ff0000" or "#ff000080", setting an error on failure.
 *
 * @param tcl The interpreter, for the error.
 * @param text The text to parse.
 * @param color Where to put the color.
 *
 * @return TCL_OK, or TCL_ERROR.
 */
PNTR_API TCL_Result pntr_tcl_get_color(TCL* tcl, const char* text, pntr_color* color);

/**
 * Parses a whole number that fits in an int, setting an error on failure.
 *
 * @param tcl The interpreter, for the error.
 * @param text The text to parse.
 * @param value Where to put the number.
 *
 * @return TCL_OK, or TCL_ERROR.
 */
PNTR_API TCL_Result pntr_tcl_get_int(TCL* tcl, const char* text, int* value);

#ifdef __cplusplus
}
#endif

/**
 * @}
 */

#endif  // PNTR_TCL_H__

#ifdef PNTR_TCL_IMPLEMENTATION
#ifndef PNTR_TCL_IMPLEMENTATION_ONCE
#define PNTR_TCL_IMPLEMENTATION_ONCE

#ifndef PNTR_TCL_NO_MICROTCL_IMPLEMENTATION
    // MicroTCL's memory goes through pntr's, so PNTR_MALLOC, PNTR_FREE and PNTR_MEMCPY apply to it.
    #ifndef MICROTCL_MALLOC
        #define MICROTCL_MALLOC(size) pntr_load_memory(size)
    #endif
    #ifndef MICROTCL_FREE
        #define MICROTCL_FREE(pointer) pntr_unload_memory(pointer)
    #endif
    #ifndef MICROTCL_MEMCPY
        #define MICROTCL_MEMCPY(destination, source, size) pntr_memory_copy((destination), (void*)(size_t)(source), (size))
    #endif
    #define MICROTCL_IMPLEMENTATION
    #include PNTR_TCL_MICROTCL_H
#endif

#include <string.h> // strcmp(), strlen(), memcpy()

#ifndef PNTR_TCL_PUTS
    #ifdef PNTR_NO_STDIO
        #define PNTR_TCL_PUTS(tcl, text, length) ((void)(tcl), (void)(text), (void)(length))
    #else
        #include <stdio.h> // fwrite()
        /**
         * Where `puts` writes, given the pntr_tcl, the text and its length. Defaults to stdout.
         */
        #define PNTR_TCL_PUTS(tcl, text, length) ((void)(tcl), fwrite((text), 1, (length), stdout))
    #endif
#endif

// Sine and cosine for arcs, from pntr when its implementation is here, or math.h otherwise.
#if defined(PNTR_SINF) && defined(PNTR_COSF)
    #define PNTR_TCL_SINF PNTR_SINF
    #define PNTR_TCL_COSF PNTR_COSF
#else
    #include <math.h> // sinf(), cosf()
    #define PNTR_TCL_SINF sinf
    #define PNTR_TCL_COSF cosf
#endif
#define PNTR_TCL_PI 3.14159265f

/**
 * The most points an arc is drawn with, and the most a polygon can have.
 */
#define PNTR_TCL_MAX_POINTS 512

#ifdef __cplusplus
extern "C" {
#endif

PNTR_API pntr_tcl* pntr_tcl_get(TCL* tcl) {
    return (pntr_tcl*)TCL_GetUserData(tcl);
}

/**
 * Writes the output of `puts` through PNTR_TCL_PUTS.
 */
static void _pntr_tcl_puts(TCL* tcl, const char* text, size_t length, void* userdata) {
    (void)tcl;
    PNTR_TCL_PUTS((pntr_tcl*)userdata, text, length);
}

/**
 * Checks how many arguments a command has, failing with its usage otherwise.
 */
static TCL_Result _pntr_tcl_args(TCL* tcl, int argc, int minimum, int maximum, const char* usage) {
    if (argc - 1 < minimum || (maximum >= 0 && argc - 1 > maximum)) {
        return TCL_WrongArgs(tcl, usage);
    }
    return TCL_OK;
}

PNTR_API TCL_Result pntr_tcl_get_int(TCL* tcl, const char* text, int* value) {
    int number = 0;
    if (TCL_ParseInt(tcl, text, &number) != TCL_OK) {
        return TCL_ERROR;
    }
    if (number > 1000000000 || number < -1000000000) {
        return TCL_Error(tcl, "integer value too large to represent: \"%s\"", text);
    }
    *value = number;
    return TCL_OK;
}

static int _pntr_tcl_hex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

PNTR_API TCL_Result pntr_tcl_get_color(TCL* tcl, const char* text, pntr_color* color) {
    // Hex, like #ff0000 or #ff000080.
    if (text[0] == '#') {
        size_t length = strlen(text + 1);
        unsigned char channels[4] = {0, 0, 0, 255};
        bool valid = length == 6 || length == 8;
        for (size_t i = 0; valid && i < length; i += 2) {
            int high = _pntr_tcl_hex(text[1 + i]);
            int low = _pntr_tcl_hex(text[2 + i]);
            valid = high >= 0 && low >= 0;
            channels[i / 2] = (unsigned char)(high * 16 + low);
        }
        if (valid) {
            *color = pntr_new_color(channels[0], channels[1], channels[2], channels[3]);
            return TCL_OK;
        }
    }

    // Not static, as pntr's colors aren't constant expressions.
    const struct {
        const char* name;
        pntr_color color;
    } colors[] = {
        {"black", PNTR_BLACK},
        {"white", PNTR_WHITE},
        {"gray", PNTR_GRAY},
        {"lightgray", PNTR_LIGHTGRAY},
        {"darkgray", PNTR_DARKGRAY},
        {"red", PNTR_RED},
        {"orange", PNTR_ORANGE},
        {"yellow", PNTR_YELLOW},
        {"gold", PNTR_GOLD},
        {"green", PNTR_GREEN},
        {"lime", PNTR_LIME},
        {"skyblue", PNTR_SKYBLUE},
        {"blue", PNTR_BLUE},
        {"purple", PNTR_PURPLE},
        {"pink", PNTR_PINK},
        {"magenta", PNTR_MAGENTA},
        {"brown", PNTR_BROWN},
        {"blank", PNTR_BLANK},
    };
    for (size_t i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
        if (strcmp(text, colors[i].name) == 0) {
            *color = colors[i].color;
            return TCL_OK;
        }
    }
    return TCL_Error(tcl, "expected a color like red or #ff0000 but got \"%s\"", text);
}

/**
 * Parses the whole numbers of the arguments from first, setting an error on the first that isn't.
 */
static TCL_Result _pntr_tcl_ints(TCL* tcl, const char* argv[], int first, int count, int* values) {
    for (int i = 0; i < count; i++) {
        if (pntr_tcl_get_int(tcl, argv[first + i], &values[i]) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    return TCL_OK;
}

/**
 * Adds an offset to a position, rounded to the nearest whole number, and clamped so that a huge
 * radius can't overflow.
 */
static int _pntr_tcl_offset(int base, float offset) {
    offset = (offset > 1.0e9f) ? 1.0e9f : (offset < -1.0e9f) ? -1.0e9f : offset;
    long long value = (long long)base + ((offset >= 0.0f) ? (long long)(offset + 0.5f) : -(long long)(-offset + 0.5f));
    return (value > 1000000000LL) ? 1000000000 : (value < -1000000000LL) ? -1000000000 : (int)value;
}

/**
 * Whether the two colors are within the tolerance of each other, for every channel.
 */
static bool _pntr_tcl_colors_match(pntr_color a, pntr_color b, int tolerance) {
    int channels[4] = {
        (int)a.rgba.r - (int)b.rgba.r,
        (int)a.rgba.g - (int)b.rgba.g,
        (int)a.rgba.b - (int)b.rgba.b,
        (int)a.rgba.a - (int)b.rgba.a,
    };
    for (int i = 0; i < 4; i++) {
        if (channels[i] > tolerance || -channels[i] > tolerance) {
            return false;
        }
    }
    return true;
}

// Drawing

static TCL_Result _pntr_tcl_clear(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_color color;
    if (_pntr_tcl_args(tcl, argc, 1, 1, "clear color") != TCL_OK || pntr_tcl_get_color(tcl, argv[1], &color) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_clear_background(((pntr_tcl*)userdata)->image, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_pixel(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[2];
    pntr_color color;
    if (_pntr_tcl_args(tcl, argc, 2, 3, "pixel x y ?color?") != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, 2, v) != TCL_OK) {
        return TCL_ERROR;
    }

    // Without a color, get it, as hex with the alpha.
    if (argc == 3) {
        color = pntr_image_get_color(((pntr_tcl*)userdata)->image, v[0], v[1]);
        return TCL_SetResultf(tcl, "#%02x%02x%02x%02x", color.rgba.r, color.rgba.g, color.rgba.b, color.rgba.a);
    }
    if (pntr_tcl_get_color(tcl, argv[3], &color) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_point(((pntr_tcl*)userdata)->image, v[0], v[1], color);
    return TCL_OK;
}

/**
 * Runs the commands shaped like "name ints... color ?thickness?", like rect and line.
 */
static TCL_Result _pntr_tcl_shape(TCL* tcl, int argc, const char* argv[], int ints, bool thick, const char* usage, int* v, pntr_color* color, int* thickness) {
    if (_pntr_tcl_args(tcl, argc, ints + 1, thick ? ints + 2 : ints + 1, usage) != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, ints, v) != TCL_OK || pntr_tcl_get_color(tcl, argv[ints + 1], color) != TCL_OK) {
        return TCL_ERROR;
    }
    *thickness = 1;
    if (thick && argc > ints + 2) {
        return pntr_tcl_get_int(tcl, argv[ints + 2], thickness);
    }
    return TCL_OK;
}

static TCL_Result _pntr_tcl_rect(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[4], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 4, true, "rect x y width height color ?thickness?", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_rectangle_thick(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], thickness, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_fillrect(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[4], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 4, false, "fillrect x y width height color", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_rectangle_fill(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_roundrect(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[5], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 5, true, "roundrect x y width height radius color ?thickness?", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_rectangle_thick_rounded(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], v[4], v[4], v[4], v[4], thickness, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_fillroundrect(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[5], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 5, false, "fillroundrect x y width height radius color", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_rectangle_rounded_fill(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], v[4], color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_line(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[4], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 4, true, "line x1 y1 x2 y2 color ?thickness?", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_line_thick(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], thickness, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_triangle(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[6], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 6, true, "triangle x1 y1 x2 y2 x3 y3 color ?thickness?", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_triangle_thick(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], v[4], v[5], thickness, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_filltriangle(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[6], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 6, false, "filltriangle x1 y1 x2 y2 x3 y3 color", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_triangle_fill(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], v[4], v[5], color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_circle(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[3], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 3, false, "circle x y radius color", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_circle(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_fillcircle(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[3], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 3, false, "fillcircle x y radius color", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_circle_fill(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_ellipse(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[4], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 4, true, "ellipse x y radiusX radiusY color ?thickness?", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_ellipse_thick(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], thickness, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_fillellipse(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[4], thickness;
    pntr_color color;
    if (_pntr_tcl_shape(tcl, argc, argv, 4, false, "fillellipse x y radiusX radiusY color", v, &color, &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_draw_ellipse_fill(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], color);
    return TCL_OK;
}

/**
 * Runs polyline, polygon and fillpolygon: a color, an optional thickness, then pairs of points.
 */
static TCL_Result _pntr_tcl_points(TCL* tcl, int argc, const char* argv[], pntr_tcl* state, int minimum, bool thick, int kind, const char* usage) {
    pntr_color color;
    if (argc < 2 || pntr_tcl_get_color(tcl, argv[1], &color) != TCL_OK) {
        return (argc < 2) ? TCL_WrongArgs(tcl, usage) : TCL_ERROR;
    }
    int first = (thick && argc % 2 == 1) ? 3 : 2;
    int thickness = 1;
    if (first == 3 && pntr_tcl_get_int(tcl, argv[2], &thickness) != TCL_OK) {
        return TCL_ERROR;
    }
    int count = (argc - first) / 2;
    if (count < minimum || (argc - first) % 2 != 0 || count > PNTR_TCL_MAX_POINTS) {
        return TCL_WrongArgs(tcl, usage);
    }

    pntr_vector points[PNTR_TCL_MAX_POINTS];
    for (int i = 0; i < count; i++) {
        if (pntr_tcl_get_int(tcl, argv[first + i * 2], &points[i].x) != TCL_OK || pntr_tcl_get_int(tcl, argv[first + i * 2 + 1], &points[i].y) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    if (kind == 0) {
        pntr_draw_polyline_thick(state->image, points, count, thickness, color);
    }
    else if (kind == 1) {
        pntr_draw_polygon_thick(state->image, points, count, thickness, color);
    }
    else {
        pntr_draw_polygon_fill(state->image, points, count, color);
    }
    return TCL_OK;
}

static TCL_Result _pntr_tcl_polyline(TCL* tcl, int argc, const char* argv[], void* userdata) {
    return _pntr_tcl_points(tcl, argc, argv, (pntr_tcl*)userdata, 2, true, 0, "polyline color ?thickness? x1 y1 x2 y2 ...");
}

static TCL_Result _pntr_tcl_polygon(TCL* tcl, int argc, const char* argv[], void* userdata) {
    return _pntr_tcl_points(tcl, argc, argv, (pntr_tcl*)userdata, 3, true, 1, "polygon color ?thickness? x1 y1 x2 y2 x3 y3 ...");
}

static TCL_Result _pntr_tcl_fillpolygon(TCL* tcl, int argc, const char* argv[], void* userdata) {
    return _pntr_tcl_points(tcl, argc, argv, (pntr_tcl*)userdata, 3, false, 2, "fillpolygon color x1 y1 x2 y2 x3 y3 ...");
}

static TCL_Result _pntr_tcl_arc(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[2] = {0, 0};
    float radius = 0.0f;
    float start = 0.0f;
    float end = 0.0f;
    pntr_color color = PNTR_BLANK;
    int thickness = 1;
    if (_pntr_tcl_args(tcl, argc, 6, 7, "arc x y radius start end color ?thickness?") != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, 2, v) != TCL_OK ||
        TCL_ParseFloat(tcl, argv[3], &radius) != TCL_OK || TCL_ParseFloat(tcl, argv[4], &start) != TCL_OK || TCL_ParseFloat(tcl, argv[5], &end) != TCL_OK ||
        pntr_tcl_get_color(tcl, argv[6], &color) != TCL_OK || (argc > 7 && pntr_tcl_get_int(tcl, argv[7], &thickness) != TCL_OK)) {
        return TCL_ERROR;
    }

    // Points along the arc, about two pixels apart, from the start to the end angle inclusive.
    float sweep = (end > start) ? end - start : start - end;
    float length = radius * sweep * PNTR_TCL_PI / 180.0f / 2.0f;
    int segments = (length < (float)(PNTR_TCL_MAX_POINTS - 5)) ? (int)length + 4 : PNTR_TCL_MAX_POINTS - 1;
    pntr_vector points[PNTR_TCL_MAX_POINTS];
    for (int i = 0; i <= segments; i++) {
        float angle = (start + (end - start) * (float)i / (float)segments) * PNTR_TCL_PI / 180.0f;
        points[i].x = _pntr_tcl_offset(v[0], radius * PNTR_TCL_COSF(angle));
        points[i].y = _pntr_tcl_offset(v[1], radius * PNTR_TCL_SINF(angle));
    }
    pntr_draw_polyline_thick(((pntr_tcl*)userdata)->image, points, segments + 1, thickness, color);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_gradient(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[4];
    pntr_color corners[4];
    if (_pntr_tcl_args(tcl, argc, 8, 8, "gradient x y width height topLeft topRight bottomLeft bottomRight") != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, 4, v) != TCL_OK) {
        return TCL_ERROR;
    }
    for (int i = 0; i < 4; i++) {
        if (pntr_tcl_get_color(tcl, argv[5 + i], &corners[i]) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    pntr_draw_rectangle_gradient(((pntr_tcl*)userdata)->image, v[0], v[1], v[2], v[3], corners[0], corners[1], corners[2], corners[3]);
    return TCL_OK;
}

static TCL_Result _pntr_tcl_text(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    int v[2];
    pntr_color color;
    if (_pntr_tcl_args(tcl, argc, 4, 4, "text x y color text") != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, 2, v) != TCL_OK || pntr_tcl_get_color(tcl, argv[3], &color) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_font* font = state->font;
    if (font == NULL) {
        if (state->defaultFont == NULL) {
            state->defaultFont = pntr_load_font_default();
        }
        font = state->defaultFont;
    }
    if (font == NULL) {
        return TCL_Error(tcl, "no font, set pntr_tcl::font or define PNTR_ENABLE_DEFAULT_FONT");
    }
    pntr_draw_text(state->image, font, argv[4], v[0], v[1], color);
    return TCL_OK;
}

/**
 * Whether the file name ends with the extension, ignoring case.
 */
static bool _pntr_tcl_has_extension(const char* fileName, const char* extension) {
    size_t length = strlen(fileName);
    size_t extensionLength = strlen(extension);
    if (length < extensionLength) {
        return false;
    }
    for (size_t i = 0; i < extensionLength; i++) {
        char c = fileName[length - extensionLength + i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        if (c != extension[i]) {
            return false;
        }
    }
    return true;
}

static TCL_Result _pntr_tcl_font(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    if (_pntr_tcl_args(tcl, argc, 1, 2, "font file ?size?, font file characters, or font default") != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_font* font = NULL;
    if (strcmp(argv[1], "default") != 0) {
        if (_pntr_tcl_has_extension(argv[1], ".ttf")) {
            int size = 16;
            if (argc > 2 && pntr_tcl_get_int(tcl, argv[2], &size) != TCL_OK) {
                return TCL_ERROR;
            }
            font = pntr_load_font_ttf(argv[1], size);
            if (font == NULL) {
                return TCL_Error(tcl, "couldn't load \"%s\", which needs PNTR_ENABLE_TTF", argv[1]);
            }
        }
        else {
            // A BMFont image, followed by the characters it has.
            if (argc < 3) {
                return TCL_WrongArgs(tcl, "font file characters");
            }
            font = pntr_load_font_bmf(argv[1], argv[2]);
            if (font == NULL) {
                return TCL_Error(tcl, "couldn't load \"%s\"", argv[1]);
            }
        }
    }

    // Replace the font the interpreter loaded before.
    pntr_unload_font(state->loadedFont);
    state->loadedFont = font;
    state->font = font;
    return TCL_OK;
}

static TCL_Result _pntr_tcl_image(TCL* tcl, int argc, const char* argv[], void* userdata) {
    int v[2];
    if (_pntr_tcl_args(tcl, argc, 3, 3, "image file x y") != TCL_OK || _pntr_tcl_ints(tcl, argv, 2, 2, v) != TCL_OK) {
        return TCL_ERROR;
    }
    pntr_image* image = pntr_load_image(argv[1]);
    if (image == NULL) {
        return TCL_Error(tcl, "couldn't load \"%s\"", argv[1]);
    }
    pntr_draw_image(((pntr_tcl*)userdata)->image, image, v[0], v[1]);
    pntr_unload_image(image);
    return TCL_OK;
}

// Image

static TCL_Result _pntr_tcl_size(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    if (argc == 1) {
        return TCL_SetResultf(tcl, "%d %d", state->image->width, state->image->height);
    }
    int v[2];
    pntr_color fill = PNTR_BLANK;
    if (_pntr_tcl_args(tcl, argc, 2, 3, "size ?width height ?color??") != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, 2, v) != TCL_OK ||
        (argc > 3 && pntr_tcl_get_color(tcl, argv[3], &fill) != TCL_OK)) {
        return TCL_ERROR;
    }
    if (v[0] <= 0 || v[1] <= 0) {
        return TCL_Error(tcl, "width and height must be positive");
    }

    // The canvas is resized in place, so the image stays the same pointer.
    if (!pntr_image_resize_canvas(state->image, v[0], v[1], 0, 0, fill)) {
        return TCL_Error(tcl, "couldn't resize to %dx%d", v[0], v[1]);
    }
    return TCL_OK;
}

static TCL_Result _pntr_tcl_screenshot(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    int scale = 1;
    if (_pntr_tcl_args(tcl, argc, 1, 2, "screenshot file ?scale?") != TCL_OK || (argc > 2 && pntr_tcl_get_int(tcl, argv[2], &scale) != TCL_OK)) {
        return TCL_ERROR;
    }
    if (scale <= 0) {
        return TCL_Error(tcl, "scale must be positive");
    }
    pntr_image* image = state->image;
    if (scale > 1) {
        image = pntr_image_scale(state->image, (float)scale, (float)scale, PNTR_FILTER_NEARESTNEIGHBOR);
        if (image == NULL) {
            return TCL_Error(tcl, "couldn't scale the image");
        }
    }
    bool saved = pntr_save_image(image, argv[1]);
    if (image != state->image) {
        pntr_unload_image(image);
    }
    return saved ? TCL_OK : TCL_Error(tcl, "couldn't save \"%s\"", argv[1]);
}

static TCL_Result _pntr_tcl_ascii(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    int columns = 80;
    if (_pntr_tcl_args(tcl, argc, 0, 1, "ascii ?columns?") != TCL_OK || (argc > 1 && pntr_tcl_get_int(tcl, argv[1], &columns) != TCL_OK)) {
        return TCL_ERROR;
    }
    if (columns <= 0 || columns > 1000) {
        return TCL_Error(tcl, "columns must be from 1 to 1000");
    }

    // Characters are about twice as tall as they are wide.
    int rows = columns * state->image->height / state->image->width / 2;
    rows = (rows > 0) ? rows : 1;
    pntr_image* scaled = pntr_image_resize(state->image, columns, rows, PNTR_FILTER_BILINEAR);
    if (scaled == NULL) {
        return TCL_Error(tcl, "couldn't scale the image");
    }
    unsigned char* gray = (unsigned char*)pntr_image_to_pixelformat(scaled, NULL, PNTR_PIXELFORMAT_GRAYSCALE);
    pntr_unload_image(scaled);
    char* text = (char*)pntr_load_memory((size_t)((columns + 1) * rows + 1));
    if (gray == NULL || text == NULL) {
        pntr_unload_memory(gray);
        pntr_unload_memory(text);
        return TCL_Error(tcl, "out of memory");
    }

    const char* characters = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
    size_t length = 0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < columns; x++) {
            text[length++] = characters[gray[y * columns + x] * 69 / 255];
        }
        if (y < rows - 1) {
            text[length++] = '\n';
        }
    }
    text[length] = '\0';
    TCL_Result result = TCL_SetResult(tcl, text);
    pntr_unload_memory(gray);
    pntr_unload_memory(text);
    return result;
}

/**
 * Whether `assert image` ignores the pixel.
 */
static bool _pntr_tcl_is_ignored(pntr_tcl* state, int x, int y) {
    for (int i = 0; i < state->ignoredCount; i++) {
        pntr_rectangle area = state->ignored[i];
        if (x >= area.x && y >= area.y && x < area.x + area.width && y < area.y + area.height) {
            return true;
        }
    }
    return false;
}

static TCL_Result _pntr_tcl_ignore(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    if (argc == 2 && strcmp(argv[1], "none") == 0) {
        state->ignoredCount = 0;
        return TCL_OK;
    }
    int v[4];
    if (_pntr_tcl_args(tcl, argc, 4, 4, "ignore x y width height, or ignore none") != TCL_OK || _pntr_tcl_ints(tcl, argv, 1, 4, v) != TCL_OK) {
        return TCL_ERROR;
    }
    if (state->ignoredCount >= PNTR_TCL_MAX_IGNORED) {
        return TCL_Error(tcl, "can only ignore %d areas", PNTR_TCL_MAX_IGNORED);
    }
    pntr_rectangle area = {v[0], v[1], v[2], v[3]};
    state->ignored[state->ignoredCount++] = area;
    return TCL_OK;
}

/**
 * assert image file ?tolerance? ?diff?
 */
static TCL_Result _pntr_tcl_assert_image(TCL* tcl, int argc, const char* argv[], pntr_tcl* state) {
    int tolerance = 0;
    if (_pntr_tcl_args(tcl, argc, 2, 4, "assert image file ?tolerance? ?diff?") != TCL_OK || (argc > 3 && pntr_tcl_get_int(tcl, argv[3], &tolerance) != TCL_OK)) {
        return TCL_ERROR;
    }
    const char* fileName = argv[2];
    const char* diffFileName = (argc > 4) ? argv[4] : NULL;
    if (state->update) {
        return pntr_save_image(state->image, fileName) ? TCL_OK : TCL_Error(tcl, "couldn't save \"%s\"", fileName);
    }

    pntr_image* expected = pntr_load_image(fileName);
    if (expected == NULL) {
        return TCL_Error(tcl, "couldn't load \"%s\"", fileName);
    }
    if (expected->width != state->image->width || expected->height != state->image->height) {
        TCL_Error(tcl, "\"%s\" is %dx%d, not %dx%d", fileName, expected->width, expected->height, state->image->width, state->image->height);
        pntr_unload_image(expected);
        return TCL_ERROR;
    }

    pntr_image* diff = (diffFileName != NULL) ? pntr_gen_image_color(expected->width, expected->height, PNTR_BLACK) : NULL;
    int different = 0;
    for (int y = 0; y < expected->height; y++) {
        for (int x = 0; x < expected->width; x++) {
            pntr_color actual = pntr_image_get_color(state->image, x, y);
            if (_pntr_tcl_is_ignored(state, x, y)) {
                if (diff != NULL) {
                    pntr_draw_point(diff, x, y, pntr_new_color(0, 0, 96, 255));
                }
            }
            else if (!_pntr_tcl_colors_match(actual, pntr_image_get_color(expected, x, y), tolerance)) {
                different++;
                if (diff != NULL) {
                    pntr_draw_point(diff, x, y, PNTR_MAGENTA);
                }
            }
            else if (diff != NULL) {
                // Matching pixels are dimmed, so the differences stand out.
                pntr_draw_point(diff, x, y, pntr_new_color((unsigned char)(actual.rgba.r / 3), (unsigned char)(actual.rgba.g / 3), (unsigned char)(actual.rgba.b / 3), 255));
            }
        }
    }
    pntr_unload_image(expected);
    if (diff != NULL) {
        if (different > 0) {
            pntr_save_image(diff, diffFileName);
        }
        pntr_unload_image(diff);
    }
    return (different > 0) ? TCL_Error(tcl, "%d pixels differ from \"%s\"", different, fileName) : TCL_OK;
}

/**
 * assert pixel x y color ?tolerance?
 */
static TCL_Result _pntr_tcl_assert_pixel(TCL* tcl, int argc, const char* argv[], pntr_tcl* state) {
    int v[2];
    int tolerance = 0;
    pntr_color expected;
    if (_pntr_tcl_args(tcl, argc, 4, 5, "assert pixel x y color ?tolerance?") != TCL_OK || _pntr_tcl_ints(tcl, argv, 2, 2, v) != TCL_OK ||
        pntr_tcl_get_color(tcl, argv[4], &expected) != TCL_OK || (argc > 5 && pntr_tcl_get_int(tcl, argv[5], &tolerance) != TCL_OK)) {
        return TCL_ERROR;
    }
    if (v[0] < 0 || v[1] < 0 || v[0] >= state->image->width || v[1] >= state->image->height) {
        return TCL_Error(tcl, "%d %d is outside of the %dx%d image", v[0], v[1], state->image->width, state->image->height);
    }
    pntr_color actual = pntr_image_get_color(state->image, v[0], v[1]);
    if (!_pntr_tcl_colors_match(actual, expected, tolerance)) {
        return TCL_Error(tcl, "pixel %d %d is #%02x%02x%02x%02x, not %s", v[0], v[1], actual.rgba.r, actual.rgba.g, actual.rgba.b, actual.rgba.a, argv[4]);
    }
    return TCL_OK;
}

static TCL_Result _pntr_tcl_assert(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    if (argc > 1 && strcmp(argv[1], "image") == 0) {
        return _pntr_tcl_assert_image(tcl, argc, argv, state);
    }
    if (argc > 1 && strcmp(argv[1], "pixel") == 0) {
        return _pntr_tcl_assert_pixel(tcl, argc, argv, state);
    }
    if (_pntr_tcl_args(tcl, argc, 1, 2, "assert expression ?message?, assert image file ?tolerance? ?diff?, or assert pixel x y color ?tolerance?") != TCL_OK) {
        return TCL_ERROR;
    }
    int truth = 0;
    if (TCL_EvalExpr(tcl, argv[1]) != TCL_OK || TCL_GetResultBoolean(tcl, &truth) != TCL_OK) {
        return TCL_ERROR;
    }
    if (!truth) {
        return (argc > 2) ? TCL_Error(tcl, "%s", argv[2]) : TCL_Error(tcl, "assertion failed: %s", argv[1]);
    }
    return TCL_SetResult(tcl, "");
}

// Scripts

/**
 * Resolves a path relative to the directory of the file being run, like C's \#include.
 */
static char* _pntr_tcl_path(pntr_tcl* state, const char* path) {
    bool absolute = path[0] == '/' || path[0] == '\\' || (path[0] != '\0' && path[1] == ':');
    size_t directory = 0;
    if (state->fileName != NULL && !absolute) {
        for (size_t i = 0; state->fileName[i] != '\0'; i++) {
            if (state->fileName[i] == '/' || state->fileName[i] == '\\') {
                directory = i + 1;
            }
        }
    }
    size_t length = strlen(path);
    char* resolved = (char*)pntr_load_memory(directory + length + 1);
    if (resolved != NULL) {
        if (directory > 0) {
            memcpy(resolved, state->fileName, directory);
        }
        memcpy(resolved + directory, path, length + 1);
    }
    return resolved;
}

/**
 * Sets the error to say which file and line it's on, unless it already does, from a `source`.
 *
 * @param fileName The file, or NULL for a script that isn't in a file.
 */
static void _pntr_tcl_locate(pntr_tcl* state, const char* fileName) {
    const char* error = TCL_GetResult(state->tcl);
    if (state->located != NULL && strcmp(error, state->located) == 0) {
        return;
    }
    size_t length = strlen(error);
    char* message = (char*)pntr_load_memory(length + 1);
    if (message == NULL) {
        return;
    }
    memcpy(message, error, length + 1);
    if (fileName != NULL) {
        TCL_SetResultf(state->tcl, "%s:%d: %s", fileName, TCL_GetErrorLine(state->tcl), message);
    }
    else {
        TCL_SetResultf(state->tcl, "line %d: %s", TCL_GetErrorLine(state->tcl), message);
    }
    pntr_unload_memory(message);

    pntr_unload_memory(state->located);
    length = strlen(TCL_GetResult(state->tcl));
    state->located = (char*)pntr_load_memory(length + 1);
    if (state->located != NULL) {
        memcpy(state->located, TCL_GetResult(state->tcl), length + 1);
    }
}

/**
 * Runs a file, with sources within it relative to it.
 */
static TCL_Result _pntr_tcl_run_file(pntr_tcl* state, const char* fileName) {
    const char* text = pntr_load_file_text(fileName);
    if (text == NULL) {
        return TCL_Error(state->tcl, "couldn't read file \"%s\"", fileName);
    }
    const char* previous = state->fileName;
    state->fileName = fileName;
    TCL_Result result = TCL_Eval(state->tcl, text);
    if (result == TCL_RETURN) {
        result = TCL_OK;
    }
    // An error without a line, like nesting too deeply, is located by the source it's from.
    if (result == TCL_ERROR && (TCL_GetErrorLine(state->tcl) > 0 || previous == NULL)) {
        _pntr_tcl_locate(state, fileName);
    }
    state->fileName = previous;
    pntr_unload_file_text(text);
    return result;
}

static TCL_Result _pntr_tcl_source(TCL* tcl, int argc, const char* argv[], void* userdata) {
    pntr_tcl* state = (pntr_tcl*)userdata;
    if (_pntr_tcl_args(tcl, argc, 1, 1, "source fileName") != TCL_OK) {
        return TCL_ERROR;
    }
    char* path = _pntr_tcl_path(state, argv[1]);
    if (path == NULL) {
        return TCL_Error(tcl, "out of memory");
    }
    TCL_Result result = _pntr_tcl_run_file(state, path);
    pntr_unload_memory(path);
    return result;
}

PNTR_API pntr_tcl* pntr_load_tcl(pntr_image* image) {
    pntr_tcl* state = (pntr_tcl*)pntr_load_memory(sizeof(pntr_tcl));
    if (state == NULL) {
        return NULL;
    }
    memset(state, 0, sizeof(pntr_tcl));
    state->image = image;
    state->tcl = TCL_Init();
    if (state->tcl == NULL) {
        pntr_unload_memory(state);
        return NULL;
    }
    TCL_SetUserData(state->tcl, state);
    TCL_SetOutput(state->tcl, _pntr_tcl_puts, state);

    static const struct {
        const char* name;
        TCL_CommandFunc func;
    } commands[] = {
        {"clear", _pntr_tcl_clear},
        {"pixel", _pntr_tcl_pixel},
        {"rect", _pntr_tcl_rect},
        {"fillrect", _pntr_tcl_fillrect},
        {"roundrect", _pntr_tcl_roundrect},
        {"fillroundrect", _pntr_tcl_fillroundrect},
        {"line", _pntr_tcl_line},
        {"polyline", _pntr_tcl_polyline},
        {"triangle", _pntr_tcl_triangle},
        {"filltriangle", _pntr_tcl_filltriangle},
        {"polygon", _pntr_tcl_polygon},
        {"fillpolygon", _pntr_tcl_fillpolygon},
        {"circle", _pntr_tcl_circle},
        {"fillcircle", _pntr_tcl_fillcircle},
        {"ellipse", _pntr_tcl_ellipse},
        {"fillellipse", _pntr_tcl_fillellipse},
        {"arc", _pntr_tcl_arc},
        {"gradient", _pntr_tcl_gradient},
        {"text", _pntr_tcl_text},
        {"font", _pntr_tcl_font},
        {"image", _pntr_tcl_image},
        {"size", _pntr_tcl_size},
        {"screenshot", _pntr_tcl_screenshot},
        {"ascii", _pntr_tcl_ascii},
        {"assert", _pntr_tcl_assert},
        {"ignore", _pntr_tcl_ignore},
        {"source", _pntr_tcl_source},
    };
    for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        if (TCL_CreateCommand(state->tcl, commands[i].name, commands[i].func, state, NULL) != TCL_OK) {
            pntr_unload_tcl(state);
            return NULL;
        }
    }
    return state;
}

PNTR_API void pntr_unload_tcl(pntr_tcl* tcl) {
    if (tcl == NULL) {
        return;
    }
    TCL_Quit(tcl->tcl);
    pntr_unload_font(tcl->defaultFont);
    pntr_unload_font(tcl->loadedFont);
    pntr_unload_memory(tcl->error);
    pntr_unload_memory(tcl->located);
    pntr_unload_memory(tcl);
}

/**
 * Keeps a copy of the result as the error, for pntr_tcl_error().
 */
static bool _pntr_tcl_finish(pntr_tcl* tcl, TCL_Result result) {
    pntr_unload_memory(tcl->error);
    size_t length = strlen(TCL_GetResult(tcl->tcl));
    tcl->error = (char*)pntr_load_memory(length + 1);
    if (tcl->error != NULL) {
        memcpy(tcl->error, TCL_GetResult(tcl->tcl), length + 1);
    }
    return result == TCL_OK;
}

PNTR_API bool pntr_tcl_eval(pntr_tcl* tcl, const char* script) {
    if (tcl == NULL || script == NULL) {
        return false;
    }
    TCL_Result result = TCL_Eval(tcl->tcl, script);
    if (result == TCL_ERROR) {
        // The line, when there's more than one.
        bool lines = false;
        for (const char* c = script; *c != '\0' && !lines; c++) {
            lines = *c == '\n';
        }
        if (lines) {
            _pntr_tcl_locate(tcl, NULL);
        }
    }
    return _pntr_tcl_finish(tcl, result);
}

PNTR_API bool pntr_tcl_eval_file(pntr_tcl* tcl, const char* fileName) {
    if (tcl == NULL || fileName == NULL) {
        return false;
    }
    return _pntr_tcl_finish(tcl, _pntr_tcl_run_file(tcl, fileName));
}

PNTR_API const char* pntr_tcl_error(pntr_tcl* tcl) {
    if (tcl == NULL) {
        return "";
    }
    return (tcl->error != NULL) ? tcl->error : TCL_GetResult(tcl->tcl);
}

#ifdef __cplusplus
}
#endif

#endif  // PNTR_TCL_IMPLEMENTATION_ONCE
#endif  // PNTR_TCL_IMPLEMENTATION
