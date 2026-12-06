/**
 * pntr_script: Draw, check and save pntr images with line-based script commands.
 *
 * A script is a list of commands, one per line, run against a target image. Each command
 * replies with "ok", "ok <value>", or "error: <reason>". Blank lines and lines starting with
 * # are ignored.
 *
 * @code
 * # face.txt
 * clear #87ceeb
 * fillcircle 100 105 70 #ffd93b
 * arc 100 105 38 25 155 black 3
 * text 76 12 black Hello!
 * assert pixel 100 105 #ffd93b
 * screenshot face.png
 * @endcode
 *
 * @code
 * pntr_image* image = pntr_gen_image_color(200, 200, PNTR_BLACK);
 * pntr_script* script = pntr_load_script(image);
 * pntr_script_run_file(script, "face.txt");
 * pntr_unload_script(script);
 * @endcode
 *
 * Commands are added with pntr_script_add_command(), which parses the command's name and
 * required arguments from its usage, like "rect <x> <y> <width> <height> <color> [thickness]".
 * A name can be more than one word, like "assert image", and the longest one that matches wins.
 *
 * Configuration:
 * - PNTR_SCRIPT_IMPLEMENTATION: Define in one source file to add the implementation.
 * - PNTR_SCRIPT_LINE_LENGTH: The longest line, reply or error. Defaults to 1024.
 * - PNTR_SCRIPT_MAX_ARGS: The most arguments a command can take. Defaults to 64.
 * - PNTR_SCRIPT_MAX_INCLUDE_DEPTH: How deeply includes can nest. Defaults to 8.
 * - PNTR_SCRIPT_API: How the functions are declared. Defaults to PNTR_API.
 *
 * pntr_script uses the C standard library's stdio.h, stdlib.h, string.h and stdarg.h. Files are
 * loaded and saved through pntr, so PNTR_LOAD_FILE and PNTR_SAVE_FILE still apply.
 *
 * @file pntr_script.h
 *
 * @copyright 2026 Rob Loach (@RobLoach, https://robloach.net)
 * @license Zlib
 *
 * Copyright (c) 2026 Rob Loach (@RobLoach, https://robloach.net)
 *
 * This software is provided "as-is", without any express or implied warranty. In no event
 * will the authors be held liable for any damages arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose, including commercial
 * applications, and to alter it and redistribute it freely, subject to the following restrictions:
 *
 *   1. The origin of this software must not be misrepresented; you must not claim that you
 *   wrote the original software. If you use this software in a product, an acknowledgment
 *   in the product documentation would be appreciated but is not required.
 *
 *   2. Altered source versions must be plainly marked as such, and must not be misrepresented
 *   as being the original software.
 *
 *   3. This notice may not be removed or altered from any source distribution.
 */
#ifndef PNTR_SCRIPT_H__
#define PNTR_SCRIPT_H__

/**
 * @defgroup pntr_script pntr_script
 * @{
 *
 * @brief Draw, check and save pntr images with line-based script commands.
 *
 * Include pntr.h first, then pntr_script.h. In one source file, define
 * `PNTR_SCRIPT_IMPLEMENTATION` before including it.
 *
 * @code
 * #define PNTR_IMPLEMENTATION
 * #include "pntr.h"
 *
 * #define PNTR_SCRIPT_IMPLEMENTATION
 * #include "pntr_script.h"
 * @endcode
 *
 * The built-in commands are:
 *
 * | Command | Description |
 * | --- | --- |
 * | `help [command]` | List the commands, or the ones that start with the name. |
 * | `echo <text>` | Reply with the text. |
 * | `include <file>` | Run the commands in another file, relative to this one. |
 * | `quit` | Stop running commands. |
 * | `clear <color>` | Fill the image with a color. |
 * | `pixel <x> <y> <color>` | Draw a pixel. |
 * | `rect <x> <y> <width> <height> <color> [thickness]` | Draw a rectangle outline. |
 * | `fillrect <x> <y> <width> <height> <color>` | Draw a filled rectangle. |
 * | `line <x1> <y1> <x2> <y2> <color> [thickness]` | Draw a line. |
 * | `polyline <color> [thickness] <x1> <y1> <x2> <y2> ...` | Draw connected lines. |
 * | `circle <x> <y> <radius> <color>` | Draw a circle outline. |
 * | `fillcircle <x> <y> <radius> <color>` | Draw a filled circle. |
 * | `arc <x> <y> <radius> <start> <end> <color> [thickness]` | Draw an arc, in degrees clockwise from the right. |
 * | `triangle <x1> <y1> <x2> <y2> <x3> <y3> <color> [thickness]` | Draw a triangle outline. |
 * | `filltriangle <x1> <y1> <x2> <y2> <x3> <y3> <color>` | Draw a filled triangle. |
 * | `polygon <color> [thickness] <x1> <y1> <x2> <y2> <x3> <y3> ...` | Draw a polygon outline. |
 * | `fillpolygon <color> <x1> <y1> <x2> <y2> <x3> <y3> ...` | Draw a filled polygon. |
 * | `ellipse <x> <y> <radiusX> <radiusY> <color> [thickness]` | Draw an ellipse outline. |
 * | `fillellipse <x> <y> <radiusX> <radiusY> <color>` | Draw a filled ellipse. |
 * | `roundrect <x> <y> <width> <height> <radius> <color> [thickness]` | Draw a rounded rectangle outline. |
 * | `fillroundrect <x> <y> <width> <height> <radius> <color>` | Draw a filled rounded rectangle. |
 * | `gradient <x> <y> <width> <height> <topLeft> <topRight> <bottomLeft> <bottomRight>` | Draw a rectangle blending between its corner colors. |
 * | `text <x> <y> <color> <text>` | Draw text with pntr_script::font, or the default font. |
 * | `font <file> [size]` | Use a TTF font at a size, a BMFont image with its characters, or `default`. |
 * | `image <file> <x> <y>` | Draw an image file. |
 * | `screenshot <file> [scale]` | Save the image, optionally scaled up. |
 * | `ascii [columns]` | Print the image as ASCII art, before the reply. |
 * | `assert image <file> [tolerance] [diff]` | Fail if the image doesn't match the file, optionally saving a diff. |
 * | `ignore <x> <y> <width> <height>` | Have `assert image` ignore an area, like a clock. |
 * | `ignore none` | Stop ignoring areas. |
 * | `assert pixel <x> <y> <color> [tolerance]` | Fail if the pixel isn't the color. |
 * | `size <width> <height> [color]` | Resize the canvas, keeping the image at the top left, and filling any new space with the color. Defaults to blank. |
 * | `get size` | Reply with the image's width and height. |
 * | `assert size <width> <height>` | Fail if the image isn't the size. |
 *
 * Arguments with spaces can be quoted with `"double quotes"`, or `{braces}` like Tcl. Commands
 * that take the rest of the line, like `echo` and `text`, use it as written, without the quotes
 * when it's a single quoted argument.
 *
 * Colors are names like `red`, or hex like `#ff0000` and `#ff000080`. The tolerance is how far
 * each color channel may be from the expected one. With pntr_script::update set, `assert image`
 * saves the image to the file rather than comparing with it, which updates reference images.
 */

#include <stdbool.h> // bool
#include <stddef.h> // size_t

#ifndef PNTR_SCRIPT_API
    /**
     * How the pntr_script functions are declared. Defaults to `PNTR_API`.
     */
    #define PNTR_SCRIPT_API PNTR_API
#endif

#ifndef PNTR_SCRIPT_LINE_LENGTH
    /**
     * The longest line, reply or error that a script can have.
     */
    #define PNTR_SCRIPT_LINE_LENGTH 1024
#endif

#ifndef PNTR_SCRIPT_MAX_ARGS
    /**
     * The most arguments that a command can take, like the points of a polyline.
     */
    #define PNTR_SCRIPT_MAX_ARGS 64
#endif

#ifndef PNTR_SCRIPT_MAX_INCLUDE_DEPTH
    /**
     * How deeply include commands can nest, to stop a script from including itself forever.
     */
    #define PNTR_SCRIPT_MAX_INCLUDE_DEPTH 8
#endif

#ifndef PNTR_SCRIPT_MAX_IGNORED
    /**
     * The most areas that `assert image` can be told to ignore.
     */
    #define PNTR_SCRIPT_MAX_IGNORED 16
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A script, which runs commands against an image.
 *
 * @see pntr_load_script()
 */
typedef struct pntr_script pntr_script;

/**
 * Runs a command.
 *
 * @param script The script running the command.
 * @param argc How many arguments the command was given, after its name.
 * @param argv The arguments, split on whitespace.
 * @param text The rest of the line after the command's name, as it was written.
 *
 * @return NULL on success, or the reason it failed. Use pntr_script_error() for a formatted reason.
 *
 * @see pntr_script_add_command()
 */
typedef const char* (*pntr_script_command_fn)(pntr_script* script, int argc, char** argv, const char* text);

/**
 * Gets a value for the `get` and `assert` commands.
 *
 * @param script The script asking for the value.
 *
 * @return The value as text, like "64 32". Use pntr_script_format() to build it.
 *
 * @see pntr_script_add_value()
 */
typedef const char* (*pntr_script_value_fn)(pntr_script* script);

/**
 * Outputs a line of a reply.
 *
 * @param script The script that is replying.
 * @param line The line, without a line ending.
 *
 * @see pntr_script::output
 */
typedef void (*pntr_script_output_fn)(pntr_script* script, const char* line);

/**
 * A command that a script can run.
 *
 * @see pntr_script_add_command()
 */
typedef struct pntr_script_command {
    const char* name; /**< The name, up to the first argument, like "assert image". */
    size_t nameLength; /**< The length of the name. */
    const char* usage; /**< How to use the command, like "rect <x> <y> <width> <height> <color> [thickness]". */
    const char* description; /**< What the command does. */
    int required; /**< How many arguments are required, from the usage's `<arguments>`. */
    pntr_script_command_fn command; /**< The function that runs the command, or NULL for a value. */
    pntr_script_value_fn value; /**< For `get` and `assert` values, the function that gets the value. */
    bool assertion; /**< For values, whether this is the `assert` command rather than `get`. */
    char* ownedName; /**< A name that the script allocated, like "get size", and unloads. */
} pntr_script_command;

/**
 * A script, which runs commands against an image.
 *
 * @see pntr_load_script()
 */
struct pntr_script {
    pntr_image* image; /**< The image that the commands draw on and check. */
    void* userData; /**< Custom data, for the application's own commands. */
    pntr_font* font; /**< The font for the text command. When NULL, the default font is loaded. */
    pntr_script_output_fn output; /**< Where replies go. Defaults to stdout. */
    bool failFast; /**< When true, the first command that fails stops the script. */
    bool update; /**< When true, `assert image` saves the image rather than comparing with it. */
    bool failed; /**< Whether any command has failed. */
    bool stopped; /**< Whether the script has stopped, from `quit` or a failure with failFast. */
    const char* fileName; /**< The file being run, or NULL. Errors say where they are within it. */
    int line; /**< The line being run. */
    int includeDepth; /**< How many includes deep the script is. */
    pntr_script_command* commands; /**< The commands that can be run. */
    int commandCount; /**< How many commands there are. */
    int commandCapacity; /**< How many commands there is room for. */
    pntr_font* defaultFont; /**< The default font, once loaded for the text command. */
    pntr_font* loadedFont; /**< The font loaded by the font command, which the script unloads. */
    pntr_rectangle ignored[PNTR_SCRIPT_MAX_IGNORED]; /**< The areas that `assert image` ignores. */
    int ignoredCount; /**< How many areas `assert image` ignores. */
    bool hasError; /**< Whether the command being run has an error. */
    char error[PNTR_SCRIPT_LINE_LENGTH]; /**< The error from the command being run. */
    char reply[PNTR_SCRIPT_LINE_LENGTH]; /**< The reply from the command being run. */
    char scratch[PNTR_SCRIPT_LINE_LENGTH]; /**< Space for pntr_script_format() and pntr_script_path(). */
};

/**
 * Creates a script that runs commands against the given image, with all the built-in commands.
 *
 * @param image The image to draw on and check. Can be changed later through pntr_script::image.
 *
 * @return The new script, or NULL on failure. Unload it with pntr_unload_script().
 */
PNTR_SCRIPT_API pntr_script* pntr_load_script(pntr_image* image);

/**
 * Unloads a script. The image is not unloaded.
 *
 * @param script The script to unload.
 */
PNTR_SCRIPT_API void pntr_unload_script(pntr_script* script);

/**
 * Adds a command, replacing any existing command with the same name.
 *
 * The name and the required arguments come from the usage. Words before the first argument are
 * the name, `<argument>` is required, and `[argument]` is optional. A command run with fewer
 * than the required arguments fails with its usage.
 *
 * @code
 * static const char* say_hello(pntr_script* script, int argc, char** argv, const char* text) {
 *     pntr_script_reply(script, "Hello, %s!", text);
 *     return NULL;
 * }
 *
 * pntr_script_add_command(script, "say hello <name>", "Reply with a greeting.", say_hello);
 * @endcode
 *
 * @param script The script to add the command to.
 * @param usage How to use the command, like "rect <x> <y> <width> <height> <color> [thickness]".
 * Must outlive the script, like a string literal.
 * @param description What the command does. Must outlive the script.
 * @param command The function that runs the command.
 *
 * @return True if the command was added.
 */
PNTR_SCRIPT_API bool pntr_script_add_command(pntr_script* script, const char* usage, const char* description, pntr_script_command_fn command);

/**
 * Adds a value, as both `get <name>`, which replies with it, and an assertion like
 * `assert <name> <value>`, which fails when it's different.
 *
 * @code
 * static const char* get_score(pntr_script* script) {
 *     return pntr_script_format(script, "%d", score);
 * }
 *
 * pntr_script_add_value(script, "score", "assert score <score>", "The player's score.", get_score);
 * @endcode
 *
 * @param script The script to add the value to.
 * @param name The value's name, like "size".
 * @param usage How to assert the value, like "assert size <width> <height>". Must outlive the script.
 * @param description What the value is. Must outlive the script.
 * @param value The function that gets the value.
 *
 * @return True if the value was added.
 */
PNTR_SCRIPT_API bool pntr_script_add_value(pntr_script* script, const char* name, const char* usage, const char* description, pntr_script_value_fn value);

/**
 * Removes a command, like one that saves files.
 *
 * @param script The script to remove the command from.
 * @param name The name of the command, like "screenshot" or "assert image".
 *
 * @return True if the command was found and removed.
 */
PNTR_SCRIPT_API bool pntr_script_remove_command(pntr_script* script, const char* name);

/**
 * Finds a command by its name.
 *
 * @param script The script to look in.
 * @param name The name of the command, like "assert image".
 *
 * @return The command, or NULL if there isn't one with that name.
 */
PNTR_SCRIPT_API pntr_script_command* pntr_script_get_command(pntr_script* script, const char* name);

/**
 * Runs a single line, replying through pntr_script::output.
 *
 * @param script The script to run the line on.
 * @param line The line to run.
 *
 * @return False if the command failed.
 */
PNTR_SCRIPT_API bool pntr_script_run_line(pntr_script* script, const char* line);

/**
 * Runs a command without replying, and without counting as a failure, to check something.
 *
 * Useful for commands that wait for a check to pass, like `until` in pntr_app.
 *
 * @code
 * if (pntr_script_check(script, "assert pixel 10 10 white") == NULL) {
 *     // The pixel is white.
 * }
 * @endcode
 *
 * @param script The script to run the command on.
 * @param line The command to run.
 *
 * @return NULL if the command succeeded, or the reason it failed, in the script's scratch space.
 */
PNTR_SCRIPT_API const char* pntr_script_check(pntr_script* script, const char* line);

/**
 * Runs each line of the text, until the end or until the script stops.
 *
 * @param script The script to run the text on.
 * @param text The lines to run.
 *
 * @return False if any of the commands failed.
 */
PNTR_SCRIPT_API bool pntr_script_run(pntr_script* script, const char* text);

/**
 * Runs each line of a file. Errors say which file and line they're on.
 *
 * @param script The script to run the file on.
 * @param fileName The file to run.
 *
 * @return False if the file couldn't be loaded, or any of its commands failed.
 */
PNTR_SCRIPT_API bool pntr_script_run_file(pntr_script* script, const char* fileName);

/**
 * Sets the reply of the command being run, which is output after "ok".
 *
 * @param script The script running the command.
 * @param format The printf() style format of the reply.
 * @param ... The values for the format.
 */
PNTR_SCRIPT_API void pntr_script_reply(pntr_script* script, const char* format, ...);

/**
 * Sets the error of the command being run. Only the first error is kept.
 *
 * @code
 * return pntr_script_error(script, "%d pixels differ", count);
 * @endcode
 *
 * @param script The script running the command.
 * @param format The printf() style format of the error.
 * @param ... The values for the format.
 *
 * @return The error, to return from the command.
 */
PNTR_SCRIPT_API const char* pntr_script_error(pntr_script* script, const char* format, ...);

/**
 * Gets the error of the command being run, like one from parsing an argument.
 *
 * @code
 * int x = pntr_script_int(script, argv[0], "x");
 * int y = pntr_script_int(script, argv[1], "y");
 * if (pntr_script_get_error(script) != NULL) {
 *     return pntr_script_get_error(script);
 * }
 * @endcode
 *
 * @param script The script running the command.
 *
 * @return The error, or NULL if there isn't one.
 */
PNTR_SCRIPT_API const char* pntr_script_get_error(pntr_script* script);

/**
 * Formats text into the script's scratch space, which is overwritten by the next call.
 *
 * @param script The script to format the text for.
 * @param format The printf() style format.
 * @param ... The values for the format.
 *
 * @return The formatted text.
 */
PNTR_SCRIPT_API const char* pntr_script_format(pntr_script* script, const char* format, ...);

/**
 * Outputs a line through pntr_script::output, before the command's reply.
 *
 * @param script The script to output the line from.
 * @param line The line, without a line ending.
 */
PNTR_SCRIPT_API void pntr_script_output(pntr_script* script, const char* line);

/**
 * Parses a whole number argument. On failure, sets an error and returns 0.
 *
 * @param script The script running the command.
 * @param arg The argument to parse.
 * @param name The name of the argument, for the error, like "width".
 *
 * @return The number, or 0 if it couldn't be parsed.
 *
 * @see pntr_script_get_error()
 */
PNTR_SCRIPT_API int pntr_script_int(pntr_script* script, const char* arg, const char* name);

/**
 * Parses a number argument. On failure, sets an error and returns 0.
 *
 * @param script The script running the command.
 * @param arg The argument to parse.
 * @param name The name of the argument, for the error, like "angle".
 *
 * @return The number, or 0 if it couldn't be parsed.
 *
 * @see pntr_script_get_error()
 */
PNTR_SCRIPT_API float pntr_script_float(pntr_script* script, const char* arg, const char* name);

/**
 * Parses a color argument, like "red", "#ff0000" or "#ff000080". On failure, sets an error and
 * returns PNTR_BLANK.
 *
 * @param script The script running the command.
 * @param arg The argument to parse.
 * @param name The name of the argument, for the error, like "color".
 *
 * @return The color, or PNTR_BLANK if it couldn't be parsed.
 *
 * @see pntr_script_get_error()
 */
PNTR_SCRIPT_API pntr_color pntr_script_color(pntr_script* script, const char* arg, const char* name);

/**
 * Resolves a path relative to the directory of the file being run, like C's \#include. Absolute
 * paths, and paths while no file is being run, are kept as they are.
 *
 * @param script The script running the command.
 * @param path The path to resolve.
 *
 * @return The resolved path, in the script's scratch space.
 */
PNTR_SCRIPT_API const char* pntr_script_path(pntr_script* script, const char* path);

#ifdef __cplusplus
}
#endif

/**
 * @}
 */

#endif  // PNTR_SCRIPT_H__

#ifdef PNTR_SCRIPT_IMPLEMENTATION
#ifndef PNTR_SCRIPT_IMPLEMENTATION_ONCE
#define PNTR_SCRIPT_IMPLEMENTATION_ONCE

#include <stdarg.h> // va_list
#include <stdio.h> // vsnprintf(), puts()
#include <stdlib.h> // strtol(), strtod()
#include <string.h> // strcmp(), strlen(), memcpy()

#ifdef __cplusplus
extern "C" {
#endif

static void _pntr_script_output_stdout(pntr_script* script, const char* line) {
    (void)script;
    puts(line);
    fflush(stdout);
}

PNTR_SCRIPT_API void pntr_script_output(pntr_script* script, const char* line) {
    if (script == NULL || line == NULL) {
        return;
    }
    if (script->output != NULL) {
        script->output(script, line);
    }
}

PNTR_SCRIPT_API const char* pntr_script_error(pntr_script* script, const char* format, ...) {
    if (script == NULL) {
        return "error";
    }
    if (!script->hasError) {
        va_list args;
        va_start(args, format);
        vsnprintf(script->error, sizeof(script->error), format, args);
        va_end(args);
        script->hasError = true;
    }
    return script->error;
}

PNTR_SCRIPT_API const char* pntr_script_get_error(pntr_script* script) {
    return (script != NULL && script->hasError) ? script->error : NULL;
}

PNTR_SCRIPT_API void pntr_script_reply(pntr_script* script, const char* format, ...) {
    if (script == NULL) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(script->reply, sizeof(script->reply), format, args);
    va_end(args);
}

PNTR_SCRIPT_API const char* pntr_script_format(pntr_script* script, const char* format, ...) {
    if (script == NULL) {
        return "";
    }
    va_list args;
    va_start(args, format);
    vsnprintf(script->scratch, sizeof(script->scratch), format, args);
    va_end(args);
    return script->scratch;
}

PNTR_SCRIPT_API int pntr_script_int(pntr_script* script, const char* arg, const char* name) {
    if (arg == NULL) {
        pntr_script_error(script, "missing %s", name);
        return 0;
    }
    char* end = NULL;
    long value = strtol(arg, &end, 10);
    if (end == arg || *end != '\0' || value > 2147483647L || value < -2147483647L) {
        pntr_script_error(script, "%s must be a whole number, got \"%s\"", name, arg);
        return 0;
    }
    return (int)value;
}

PNTR_SCRIPT_API float pntr_script_float(pntr_script* script, const char* arg, const char* name) {
    if (arg == NULL) {
        pntr_script_error(script, "missing %s", name);
        return 0.0f;
    }
    char* end = NULL;
    double value = strtod(arg, &end);
    // Not a number, infinity, or too big for a float, are all rejected.
    if (end == arg || *end != '\0' || !(value >= -3.0e38 && value <= 3.0e38)) {
        pntr_script_error(script, "%s must be a number, got \"%s\"", name, arg);
        return 0.0f;
    }
    return (float)value;
}

// Sine and cosine for arcs, from pntr when its implementation is here, or math.h otherwise.
#if defined(PNTR_SINF) && defined(PNTR_COSF)
    #define PNTR_SCRIPT_SINF PNTR_SINF
    #define PNTR_SCRIPT_COSF PNTR_COSF
#else
    #include <math.h> // sinf(), cosf()
    #define PNTR_SCRIPT_SINF sinf
    #define PNTR_SCRIPT_COSF cosf
#endif
#define PNTR_SCRIPT_PI 3.14159265f

/**
 * The most points an arc is drawn with.
 */
#define PNTR_SCRIPT_ARC_POINTS 512

/**
 * Adds an offset to a position, rounded to the nearest whole number, away from zero at the halfway point.
 */
static int _pntr_script_round(int base, float offset) {
    // Clamped, so a huge radius or a center near the edge of an int can't overflow.
    offset = (offset > 1.0e9f) ? 1.0e9f : (offset < -1.0e9f) ? -1.0e9f : offset;
    long long value = (long long)base + ((offset >= 0.0f) ? (long long)(offset + 0.5f) : -(long long)(-offset + 0.5f));
    return (value > 1000000000LL) ? 1000000000 : (value < -1000000000LL) ? -1000000000 : (int)value;
}

static int _pntr_script_hex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

PNTR_SCRIPT_API pntr_color pntr_script_color(pntr_script* script, const char* arg, const char* name) {
    if (arg == NULL) {
        pntr_script_error(script, "missing %s", name);
        return PNTR_BLANK;
    }

    // Hex, like #ff0000 or #ff000080.
    if (arg[0] == '#') {
        size_t length = strlen(arg + 1);
        unsigned char channels[4] = {0, 0, 0, 255};
        bool valid = length == 6 || length == 8;
        for (size_t i = 0; valid && i < length; i += 2) {
            int high = _pntr_script_hex(arg[1 + i]);
            int low = _pntr_script_hex(arg[2 + i]);
            valid = high >= 0 && low >= 0;
            channels[i / 2] = (unsigned char)(high * 16 + low);
        }
        if (valid) {
            return pntr_new_color(channels[0], channels[1], channels[2], channels[3]);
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
        if (strcmp(arg, colors[i].name) == 0) {
            return colors[i].color;
        }
    }

    pntr_script_error(script, "%s must be a color like red or #ff0000, got \"%s\"", name, arg);
    return PNTR_BLANK;
}

PNTR_SCRIPT_API const char* pntr_script_path(pntr_script* script, const char* path) {
    if (script == NULL || path == NULL) {
        return path;
    }

    bool absolute = path[0] == '/' || path[0] == '\\' || (path[0] != '\0' && path[1] == ':');
    size_t directory = 0;
    if (script->fileName != NULL && !absolute) {
        for (size_t i = 0; script->fileName[i] != '\0'; i++) {
            if (script->fileName[i] == '/' || script->fileName[i] == '\\') {
                directory = i + 1;
            }
        }
    }
    return pntr_script_format(script, "%.*s%s", (int)directory, script->fileName != NULL ? script->fileName : "", path);
}

/**
 * Counts the required <arguments> in a usage.
 */
static int _pntr_script_required(const char* usage) {
    int required = 0;
    for (const char* c = usage; *c != '\0'; c++) {
        if (*c == '<') {
            required++;
        }
    }
    return required;
}

/**
 * The length of the usage's name, which is everything before the first argument.
 */
static size_t _pntr_script_name_length(const char* usage) {
    size_t length = strcspn(usage, "<[");
    while (length > 0 && (usage[length - 1] == ' ' || usage[length - 1] == '\t')) {
        length--;
    }
    return length;
}

static pntr_script_command* _pntr_script_find(pntr_script* script, const char* name, size_t length) {
    for (int i = 0; i < script->commandCount; i++) {
        pntr_script_command* command = &script->commands[i];
        if (command->nameLength == length && strncmp(command->name, name, length) == 0) {
            return command;
        }
    }
    return NULL;
}

static bool _pntr_script_add(pntr_script* script, pntr_script_command command) {
    pntr_script_command* existing = _pntr_script_find(script, command.name, command.nameLength);
    if (existing != NULL) {
        pntr_unload_memory(existing->ownedName);
        *existing = command;
        return true;
    }

    // Grow the list. pntr has no realloc, so the commands are copied over.
    if (script->commandCount >= script->commandCapacity) {
        int capacity = (script->commandCapacity > 0) ? script->commandCapacity * 2 : 32;
        pntr_script_command* commands = (pntr_script_command*)pntr_load_memory(sizeof(pntr_script_command) * (size_t)capacity);
        if (commands == NULL) {
            return false;
        }
        if (script->commands != NULL) {
            pntr_memory_copy(commands, script->commands, sizeof(pntr_script_command) * (size_t)script->commandCount);
            pntr_unload_memory(script->commands);
        }
        script->commands = commands;
        script->commandCapacity = capacity;
    }

    script->commands[script->commandCount++] = command;
    return true;
}

PNTR_SCRIPT_API bool pntr_script_add_command(pntr_script* script, const char* usage, const char* description, pntr_script_command_fn command) {
    if (script == NULL || usage == NULL || command == NULL) {
        return false;
    }

    pntr_script_command entry;
    memset(&entry, 0, sizeof(entry));
    entry.name = usage;
    entry.nameLength = _pntr_script_name_length(usage);
    entry.usage = usage;
    entry.description = (description != NULL) ? description : "";
    entry.required = _pntr_script_required(usage);
    entry.command = command;
    if (entry.nameLength == 0) {
        return false;
    }
    return _pntr_script_add(script, entry);
}

PNTR_SCRIPT_API bool pntr_script_add_value(pntr_script* script, const char* name, const char* usage, const char* description, pntr_script_value_fn value) {
    if (script == NULL || name == NULL || usage == NULL || value == NULL) {
        return false;
    }

    // `get <name>`, with a name the script owns.
    size_t length = strlen(name);
    char* getName = (char*)pntr_load_memory(length + 5);
    if (getName == NULL) {
        return false;
    }
    memcpy(getName, "get ", 4);
    memcpy(getName + 4, name, length + 1);

    pntr_script_command get;
    memset(&get, 0, sizeof(get));
    get.name = getName;
    get.nameLength = length + 4;
    get.usage = getName;
    get.description = (description != NULL) ? description : "";
    get.value = value;
    get.ownedName = getName;
    if (!_pntr_script_add(script, get)) {
        pntr_unload_memory(getName);
        return false;
    }

    // An assertion, like `assert <name> <value>`.
    pntr_script_command assertion;
    memset(&assertion, 0, sizeof(assertion));
    assertion.name = usage;
    assertion.nameLength = _pntr_script_name_length(usage);
    assertion.usage = usage;
    assertion.description = get.description;
    assertion.required = _pntr_script_required(usage);
    assertion.value = value;
    assertion.assertion = true;
    return _pntr_script_add(script, assertion);
}

PNTR_SCRIPT_API bool pntr_script_remove_command(pntr_script* script, const char* name) {
    if (script == NULL || name == NULL) {
        return false;
    }
    pntr_script_command* command = _pntr_script_find(script, name, strlen(name));
    if (command == NULL) {
        return false;
    }
    pntr_unload_memory(command->ownedName);
    int index = (int)(command - script->commands);
    for (int i = index; i < script->commandCount - 1; i++) {
        script->commands[i] = script->commands[i + 1];
    }
    script->commandCount--;
    return true;
}

PNTR_SCRIPT_API pntr_script_command* pntr_script_get_command(pntr_script* script, const char* name) {
    if (script == NULL || name == NULL) {
        return NULL;
    }
    return _pntr_script_find(script, name, strlen(name));
}

/**
 * Finds the command for the words, trying the longest names first.
 *
 * @param used Set to how many words the command's name took.
 */
static pntr_script_command* _pntr_script_match(pntr_script* script, char** words, int count, int* used) {
    char name[PNTR_SCRIPT_LINE_LENGTH];
    for (int n = (count < 3) ? count : 3; n >= 1; n--) {
        // Join the first n words with single spaces.
        size_t length = 0;
        for (int i = 0; i < n; i++) {
            int written = snprintf(name + length, sizeof(name) - length, (i > 0) ? " %s" : "%s", words[i]);
            if (written < 0 || (size_t)written >= sizeof(name) - length) {
                return NULL;
            }
            length += (size_t)written;
        }

        pntr_script_command* command = _pntr_script_find(script, name, length);
        if (command != NULL) {
            *used = n;
            return command;
        }
    }
    return NULL;
}

/**
 * Reads a word, which can be "quoted" with \" and \\ escapes, or {braced} as written, like Tcl.
 *
 * @param text Where the word starts, after any whitespace.
 * @param out Where to write the word without its quotes, or NULL to only skip it. Must have
 * room for the rest of the text.
 * @param error Set to the reason the word couldn't be read.
 *
 * @return Where the word ends, or NULL on error.
 */
static const char* _pntr_script_scan(const char* text, char* out, const char** error) {
    const char* c = text;
    size_t length = 0;
    if (*c == '"') {
        for (c++; *c != '\0' && *c != '"'; c++) {
            if (*c == '\\' && (c[1] == '"' || c[1] == '\\')) {
                c++;
            }
            if (out != NULL) {
                out[length++] = *c;
            }
        }
        if (*c != '"') {
            *error = "missing a closing quote";
            return NULL;
        }
        c++;
    }
    else if (*c == '{') {
        int depth = 1;
        for (c++; *c != '\0'; c++) {
            depth += (*c == '{') ? 1 : (*c == '}') ? -1 : 0;
            if (depth == 0) {
                break;
            }
            if (out != NULL) {
                out[length++] = *c;
            }
        }
        if (*c != '}') {
            *error = "missing a closing brace";
            return NULL;
        }
        c++;
    }
    else {
        for (; *c != '\0' && *c != ' ' && *c != '\t'; c++) {
            if (out != NULL) {
                out[length++] = *c;
            }
        }
        if (out != NULL) {
            out[length] = '\0';
        }
        return c;
    }

    if (*c != '\0' && *c != ' ' && *c != '\t') {
        *error = "extra characters after a closing quote or brace";
        return NULL;
    }
    if (out != NULL) {
        out[length] = '\0';
    }
    return c;
}

/**
 * Skips the given number of words, which may be quoted.
 */
static const char* _pntr_script_skip_words(const char* text, int words) {
    const char* error = NULL;
    text += strspn(text, " \t");
    for (int i = 0; i < words && *text != '\0'; i++) {
        const char* end = _pntr_script_scan(text, NULL, &error);
        if (end == NULL) {
            return text + strlen(text);
        }
        text = end + strspn(end, " \t");
    }
    return text;
}

/**
 * The text after the given number of words, as written. When that text is a single quoted
 * word, it's unquoted, so `echo "  two words"` replies with the spaces kept.
 *
 * @param out Room for the unquoted text, at least PNTR_SCRIPT_LINE_LENGTH long.
 */
static const char* _pntr_script_rest(const char* text, int words, char* out) {
    const char* rest = _pntr_script_skip_words(text, words);
    if (*rest == '"' || *rest == '{') {
        const char* error = NULL;
        const char* end = _pntr_script_scan(rest, out, &error);
        if (end != NULL && end[strspn(end, " \t")] == '\0') {
            return out;
        }
    }
    return rest;
}

/**
 * Runs a value's `get` or `assert` command.
 */
static const char* _pntr_script_value(pntr_script* script, pntr_script_command* command, int argc, char** argv) {
    const char* value = command->value(script);
    if (pntr_script_get_error(script) != NULL) {
        return pntr_script_get_error(script);
    }
    if (value == NULL) {
        value = "";
    }
    if (!command->assertion) {
        pntr_script_reply(script, "%s", value);
        return NULL;
    }

    // Compare word by word, so spacing doesn't matter.
    char expected[PNTR_SCRIPT_LINE_LENGTH] = {0};
    size_t length = 0;
    for (int i = 0; i < argc; i++) {
        int written = snprintf(expected + length, sizeof(expected) - length, (i > 0) ? " %s" : "%s", argv[i]);
        if (written < 0 || (size_t)written >= sizeof(expected) - length) {
            return "the expected value is too long";
        }
        length += (size_t)written;
    }
    if (strcmp(value, expected) != 0) {
        // "assert size" fails with "size is 64 32".
        const char* name = _pntr_script_skip_words(command->name, 1);
        int nameLength = (int)(command->nameLength - (size_t)(name - command->name));
        return pntr_script_error(script, "%.*s is %s", nameLength, name, value);
    }
    return NULL;
}

/**
 * Runs the command on a line, returning NULL on success or the reason it failed.
 */
static const char* _pntr_script_command(pntr_script* script, const char* line) {
    char buffer[PNTR_SCRIPT_LINE_LENGTH];
    size_t length = strlen(line);
    if (length >= sizeof(buffer)) {
        return "the line is too long";
    }
    memcpy(buffer, line, length + 1);

    // Split the line into words, unquoting them into the buffer one after another.
    char* words[PNTR_SCRIPT_MAX_ARGS + 3];
    int count = 0;
    const char* c = line + strspn(line, " \t");
    char* out = buffer;
    while (*c != '\0') {
        if (count >= PNTR_SCRIPT_MAX_ARGS + 3) {
            return "too many arguments";
        }
        const char* error = NULL;
        const char* end = _pntr_script_scan(c, out, &error);
        if (end == NULL) {
            return error;
        }
        words[count++] = out;
        out += strlen(out) + 1;
        c = end + strspn(end, " \t");
    }
    if (count == 0) {
        return NULL;
    }

    int used = 0;
    pntr_script_command* command = _pntr_script_match(script, words, count, &used);
    if (command == NULL) {
        return pntr_script_error(script, "unknown command \"%s\", see help", words[0]);
    }

    int argc = count - used;
    char** argv = words + used;
    if (argc < command->required) {
        return pntr_script_error(script, "usage: %s", command->usage);
    }
    if (command->value != NULL) {
        return _pntr_script_value(script, command, argc, argv);
    }

    char rest[PNTR_SCRIPT_LINE_LENGTH];
    const char* error = command->command(script, argc, argv, _pntr_script_rest(line, used, rest));
    if (error == NULL) {
        error = pntr_script_get_error(script);
    }
    return error;
}

/**
 * Outputs an error, saying where it is, and stops the script with failFast.
 */
static void _pntr_script_fail(pntr_script* script, const char* error) {
    char output[PNTR_SCRIPT_LINE_LENGTH * 2];
    if (script->fileName != NULL) {
        snprintf(output, sizeof(output), "error: %s:%d: %s", script->fileName, script->line, error);
    }
    else {
        snprintf(output, sizeof(output), "error: %s", error);
    }
    script->failed = true;
    if (script->failFast) {
        script->stopped = true;
    }
    pntr_script_output(script, output);
}

PNTR_SCRIPT_API bool pntr_script_run_line(pntr_script* script, const char* line) {
    if (script == NULL || line == NULL || script->stopped) {
        return false;
    }

    // Comments and blank lines.
    const char* start = line + strspn(line, " \t");
    size_t length = strcspn(start, "\r\n");
    if (length == 0 || start[0] == '#') {
        return true;
    }

    // Trim the line ending.
    char trimmed[PNTR_SCRIPT_LINE_LENGTH];
    const char* error = NULL;
    if (length >= sizeof(trimmed)) {
        error = "the line is too long";
    }
    else {
        memcpy(trimmed, start, length);
        trimmed[length] = '\0';
        script->hasError = false;
        script->error[0] = '\0';
        script->reply[0] = '\0';
        error = _pntr_script_command(script, trimmed);
    }

    if (error != NULL) {
        _pntr_script_fail(script, error);
        return false;
    }

    char output[PNTR_SCRIPT_LINE_LENGTH + 4];
    if (script->reply[0] != '\0') {
        snprintf(output, sizeof(output), "ok %s", script->reply);
    }
    else {
        snprintf(output, sizeof(output), "ok");
    }
    pntr_script_output(script, output);
    return true;
}

PNTR_SCRIPT_API const char* pntr_script_check(pntr_script* script, const char* line) {
    if (script == NULL || line == NULL) {
        return "missing a command";
    }

    // Keep the error and reply of a command that's running this check.
    bool hasError = script->hasError;
    char error[PNTR_SCRIPT_LINE_LENGTH];
    char reply[PNTR_SCRIPT_LINE_LENGTH];
    memcpy(error, script->error, sizeof(error));
    memcpy(reply, script->reply, sizeof(reply));

    script->hasError = false;
    script->error[0] = '\0';
    script->reply[0] = '\0';
    const char* result = _pntr_script_command(script, line + strspn(line, " \t"));
    if (result != NULL) {
        result = pntr_script_format(script, "%s", result);
    }

    script->hasError = hasError;
    memcpy(script->error, error, sizeof(error));
    memcpy(script->reply, reply, sizeof(reply));
    return result;
}

PNTR_SCRIPT_API bool pntr_script_run(pntr_script* script, const char* text) {
    if (script == NULL || text == NULL) {
        return false;
    }

    bool succeeded = true;
    const char* start = text;
    while (*start != '\0' && !script->stopped) {
        size_t length = strcspn(start, "\n");
        script->line++;

        char line[PNTR_SCRIPT_LINE_LENGTH];
        if (length >= sizeof(line)) {
            _pntr_script_fail(script, "the line is too long");
            succeeded = false;
        }
        else {
            memcpy(line, start, length);
            line[length] = '\0';
            if (!pntr_script_run_line(script, line)) {
                succeeded = false;
            }
        }

        start += length;
        if (*start == '\n') {
            start++;
        }
    }
    return succeeded;
}

/**
 * Runs a file, reporting whether it could be loaded.
 */
static bool _pntr_script_run_file(pntr_script* script, const char* fileName, bool* loaded) {
    const char* text = pntr_load_file_text(fileName);
    *loaded = text != NULL;
    if (text == NULL) {
        return false;
    }

    // Keep a copy of the name, as the caller's may be the script's scratch space.
    size_t length = strlen(fileName);
    char* name = (char*)pntr_load_memory(length + 1);
    if (name == NULL) {
        pntr_unload_file_text(text);
        return false;
    }
    memcpy(name, fileName, length + 1);

    const char* previousFileName = script->fileName;
    int previousLine = script->line;
    script->fileName = name;
    script->line = 0;

    bool succeeded = pntr_script_run(script, text);

    script->fileName = previousFileName;
    script->line = previousLine;
    pntr_unload_memory(name);
    pntr_unload_file_text(text);
    return succeeded;
}

PNTR_SCRIPT_API bool pntr_script_run_file(pntr_script* script, const char* fileName) {
    if (script == NULL || fileName == NULL) {
        return false;
    }

    bool loaded;
    bool succeeded = _pntr_script_run_file(script, fileName, &loaded);
    if (!loaded) {
        _pntr_script_fail(script, pntr_script_format(script, "could not open %s", fileName));
    }
    return succeeded;
}

/**
 * Whether the two colors are within the tolerance of each other, for every channel.
 */
static bool _pntr_script_colors_match(pntr_color a, pntr_color b, int tolerance) {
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

// Script commands

static const char* _pntr_script_help(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)argv;

    // With a name, only the commands that start with it, like "help assert".
    size_t length = strlen(text);
    int shown = 0;
    for (int i = 0; i < script->commandCount; i++) {
        pntr_script_command* command = &script->commands[i];
        if (length > 0 && (command->nameLength < length || strncmp(command->name, text, length) != 0 ||
            (command->nameLength > length && command->name[length] != ' '))) {
            continue;
        }
        char line[PNTR_SCRIPT_LINE_LENGTH];
        snprintf(line, sizeof(line), "%s - %s", command->usage, command->description);
        pntr_script_output(script, line);
        shown++;
    }
    return (shown > 0) ? NULL : pntr_script_error(script, "unknown command \"%s\"", text);
}

static const char* _pntr_script_echo(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)argv;
    pntr_script_reply(script, "%s", text);
    return NULL;
}

static const char* _pntr_script_include(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    if (script->includeDepth >= PNTR_SCRIPT_MAX_INCLUDE_DEPTH) {
        return "includes are nested too deeply";
    }

    char path[PNTR_SCRIPT_LINE_LENGTH];
    snprintf(path, sizeof(path), "%s", pntr_script_path(script, argv[0]));

    bool loaded;
    script->includeDepth++;
    bool succeeded = _pntr_script_run_file(script, path, &loaded);
    script->includeDepth--;
    if (!loaded) {
        return pntr_script_error(script, "could not open %s", argv[0]);
    }
    return succeeded ? NULL : "a command in the included file failed";
}

static const char* _pntr_script_quit(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)argv;
    (void)text;
    script->stopped = true;
    return NULL;
}

// Drawing commands

static const char* _pntr_script_clear(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    pntr_color color = pntr_script_color(script, argv[0], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_clear_background(script->image, color);
    }
    return NULL;
}

static const char* _pntr_script_pixel(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    pntr_color color = pntr_script_color(script, argv[2], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_point(script->image, x, y, color);
    }
    return NULL;
}

static const char* _pntr_script_rect(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int width = pntr_script_int(script, argv[2], "width");
    int height = pntr_script_int(script, argv[3], "height");
    pntr_color color = pntr_script_color(script, argv[4], "color");
    int thickness = (argc > 5) ? pntr_script_int(script, argv[5], "thickness") : 1;
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_rectangle_thick(script->image, x, y, width, height, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_fillrect(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int width = pntr_script_int(script, argv[2], "width");
    int height = pntr_script_int(script, argv[3], "height");
    pntr_color color = pntr_script_color(script, argv[4], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_rectangle_fill(script->image, x, y, width, height, color);
    }
    return NULL;
}

static const char* _pntr_script_line(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x1 = pntr_script_int(script, argv[0], "x1");
    int y1 = pntr_script_int(script, argv[1], "y1");
    int x2 = pntr_script_int(script, argv[2], "x2");
    int y2 = pntr_script_int(script, argv[3], "y2");
    pntr_color color = pntr_script_color(script, argv[4], "color");
    int thickness = (argc > 5) ? pntr_script_int(script, argv[5], "thickness") : 1;
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_line_thick(script->image, x1, y1, x2, y2, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_polyline(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;

    // The color, then an optional thickness, then pairs of points.
    pntr_color color = pntr_script_color(script, argv[0], "color");
    int first = (argc % 2 == 0) ? 2 : 1;
    int thickness = (first == 2) ? pntr_script_int(script, argv[1], "thickness") : 1;
    int count = (argc - first) / 2;
    if (count < 2) {
        return "usage: polyline <color> [thickness] <x1> <y1> <x2> <y2> ...";
    }

    pntr_vector points[PNTR_SCRIPT_MAX_ARGS / 2];
    for (int i = 0; i < count; i++) {
        points[i].x = pntr_script_int(script, argv[first + i * 2], "x");
        points[i].y = pntr_script_int(script, argv[first + i * 2 + 1], "y");
    }
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_polyline_thick(script->image, points, count, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_circle(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int radius = pntr_script_int(script, argv[2], "radius");
    pntr_color color = pntr_script_color(script, argv[3], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_circle(script->image, x, y, radius, color);
    }
    return NULL;
}

static const char* _pntr_script_fillcircle(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int radius = pntr_script_int(script, argv[2], "radius");
    pntr_color color = pntr_script_color(script, argv[3], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_circle_fill(script->image, x, y, radius, color);
    }
    return NULL;
}

static const char* _pntr_script_arc(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    float radius = pntr_script_float(script, argv[2], "radius");
    float start = pntr_script_float(script, argv[3], "start");
    float end = pntr_script_float(script, argv[4], "end");
    pntr_color color = pntr_script_color(script, argv[5], "color");
    int thickness = (argc > 6) ? pntr_script_int(script, argv[6], "thickness") : 1;
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }

    // Points along the arc, about two pixels apart, from the start to the end angle inclusive.
    // pntr_draw_arc() truncates its points and stops a segment short of the end, so the arc is
    // drawn as a polyline of rounded points instead.
    float sweep = (end > start) ? end - start : start - end;
    float length = radius * sweep * PNTR_SCRIPT_PI / 180.0f / 2.0f;
    int segments = (length < (float)(PNTR_SCRIPT_ARC_POINTS - 5)) ? (int)length + 4 : PNTR_SCRIPT_ARC_POINTS - 1;
    pntr_vector points[PNTR_SCRIPT_ARC_POINTS];
    for (int i = 0; i <= segments; i++) {
        float angle = (start + (end - start) * (float)i / (float)segments) * PNTR_SCRIPT_PI / 180.0f;
        points[i].x = _pntr_script_round(x, radius * PNTR_SCRIPT_COSF(angle));
        points[i].y = _pntr_script_round(y, radius * PNTR_SCRIPT_SINF(angle));
    }
    pntr_draw_polyline_thick(script->image, points, segments + 1, thickness, color);
    return NULL;
}

static const char* _pntr_script_text(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    pntr_color color = pntr_script_color(script, argv[2], "color");
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }

    pntr_font* font = script->font;
    if (font == NULL) {
        if (script->defaultFont == NULL) {
            script->defaultFont = pntr_load_font_default();
        }
        font = script->defaultFont;
    }
    if (font == NULL) {
        return "no font, set pntr_script::font or define PNTR_ENABLE_DEFAULT_FONT";
    }
    char rest[PNTR_SCRIPT_LINE_LENGTH];
    pntr_draw_text(script->image, font, _pntr_script_rest(text, 3, rest), x, y, color);
    return NULL;
}

static const char* _pntr_script_triangle(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x1 = pntr_script_int(script, argv[0], "x1");
    int y1 = pntr_script_int(script, argv[1], "y1");
    int x2 = pntr_script_int(script, argv[2], "x2");
    int y2 = pntr_script_int(script, argv[3], "y2");
    int x3 = pntr_script_int(script, argv[4], "x3");
    int y3 = pntr_script_int(script, argv[5], "y3");
    pntr_color color = pntr_script_color(script, argv[6], "color");
    int thickness = (argc > 7) ? pntr_script_int(script, argv[7], "thickness") : 1;
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_triangle_thick(script->image, x1, y1, x2, y2, x3, y3, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_filltriangle(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x1 = pntr_script_int(script, argv[0], "x1");
    int y1 = pntr_script_int(script, argv[1], "y1");
    int x2 = pntr_script_int(script, argv[2], "x2");
    int y2 = pntr_script_int(script, argv[3], "y2");
    int x3 = pntr_script_int(script, argv[4], "x3");
    int y3 = pntr_script_int(script, argv[5], "y3");
    pntr_color color = pntr_script_color(script, argv[6], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_triangle_fill(script->image, x1, y1, x2, y2, x3, y3, color);
    }
    return NULL;
}

/**
 * Runs polygon and fillpolygon: the color, an optional thickness, then at least three points.
 */
static const char* _pntr_script_polygon_points(pntr_script* script, int argc, char** argv, bool fill) {
    pntr_color color = pntr_script_color(script, argv[0], "color");
    int first = (!fill && argc % 2 == 0) ? 2 : 1;
    int thickness = (first == 2) ? pntr_script_int(script, argv[1], "thickness") : 1;
    int count = (argc - first) / 2;
    if (count < 3 || (argc - first) % 2 != 0) {
        return fill ? "usage: fillpolygon <color> <x1> <y1> <x2> <y2> <x3> <y3> ..." : "usage: polygon <color> [thickness] <x1> <y1> <x2> <y2> <x3> <y3> ...";
    }

    pntr_vector points[PNTR_SCRIPT_MAX_ARGS / 2];
    for (int i = 0; i < count; i++) {
        points[i].x = pntr_script_int(script, argv[first + i * 2], "x");
        points[i].y = pntr_script_int(script, argv[first + i * 2 + 1], "y");
    }
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    if (fill) {
        pntr_draw_polygon_fill(script->image, points, count, color);
    }
    else {
        pntr_draw_polygon_thick(script->image, points, count, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_polygon(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    return _pntr_script_polygon_points(script, argc, argv, false);
}

static const char* _pntr_script_fillpolygon(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    return _pntr_script_polygon_points(script, argc, argv, true);
}

static const char* _pntr_script_ellipse(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int radiusX = pntr_script_int(script, argv[2], "radiusX");
    int radiusY = pntr_script_int(script, argv[3], "radiusY");
    pntr_color color = pntr_script_color(script, argv[4], "color");
    int thickness = (argc > 5) ? pntr_script_int(script, argv[5], "thickness") : 1;
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_ellipse_thick(script->image, x, y, radiusX, radiusY, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_fillellipse(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int radiusX = pntr_script_int(script, argv[2], "radiusX");
    int radiusY = pntr_script_int(script, argv[3], "radiusY");
    pntr_color color = pntr_script_color(script, argv[4], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_ellipse_fill(script->image, x, y, radiusX, radiusY, color);
    }
    return NULL;
}

static const char* _pntr_script_roundrect(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int width = pntr_script_int(script, argv[2], "width");
    int height = pntr_script_int(script, argv[3], "height");
    int radius = pntr_script_int(script, argv[4], "radius");
    pntr_color color = pntr_script_color(script, argv[5], "color");
    int thickness = (argc > 6) ? pntr_script_int(script, argv[6], "thickness") : 1;
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_rectangle_thick_rounded(script->image, x, y, width, height, radius, radius, radius, radius, thickness, color);
    }
    return NULL;
}

static const char* _pntr_script_fillroundrect(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int width = pntr_script_int(script, argv[2], "width");
    int height = pntr_script_int(script, argv[3], "height");
    int radius = pntr_script_int(script, argv[4], "radius");
    pntr_color color = pntr_script_color(script, argv[5], "color");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_rectangle_rounded_fill(script->image, x, y, width, height, radius, color);
    }
    return NULL;
}

static const char* _pntr_script_gradient(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    int width = pntr_script_int(script, argv[2], "width");
    int height = pntr_script_int(script, argv[3], "height");
    pntr_color topLeft = pntr_script_color(script, argv[4], "topLeft");
    pntr_color topRight = pntr_script_color(script, argv[5], "topRight");
    pntr_color bottomLeft = pntr_script_color(script, argv[6], "bottomLeft");
    pntr_color bottomRight = pntr_script_color(script, argv[7], "bottomRight");
    if (pntr_script_get_error(script) == NULL) {
        pntr_draw_rectangle_gradient(script->image, x, y, width, height, topLeft, topRight, bottomLeft, bottomRight);
    }
    return NULL;
}

/**
 * Whether the file name ends with the extension, ignoring case.
 */
static bool _pntr_script_has_extension(const char* fileName, const char* extension) {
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

static const char* _pntr_script_font(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    pntr_font* font = NULL;
    if (strcmp(argv[0], "default") == 0) {
        font = NULL;
    }
    else if (_pntr_script_has_extension(argv[0], ".ttf")) {
        int size = (argc > 1) ? pntr_script_int(script, argv[1], "size") : 16;
        if (pntr_script_get_error(script) != NULL) {
            return NULL;
        }
        font = pntr_load_font_ttf(argv[0], size);
        if (font == NULL) {
            return pntr_script_error(script, "could not load %s, which needs PNTR_ENABLE_TTF", argv[0]);
        }
    }
    else {
        // A BMFont image, followed by the characters it has.
        if (argc < 2) {
            return "usage: font <file.png> <characters>, font <file.ttf> [size], or font default";
        }
        char rest[PNTR_SCRIPT_LINE_LENGTH];
        font = pntr_load_font_bmf(argv[0], _pntr_script_rest(text, 1, rest));
        if (font == NULL) {
            return pntr_script_error(script, "could not load %s", argv[0]);
        }
    }

    // Replace the font the script loaded before, if it's still the one in use.
    if (script->font == script->loadedFont) {
        script->font = NULL;
    }
    pntr_unload_font(script->loadedFont);
    script->loadedFont = font;
    script->font = font;
    return NULL;
}

static const char* _pntr_script_image(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    int x = pntr_script_int(script, argv[1], "x");
    int y = pntr_script_int(script, argv[2], "y");
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    pntr_image* image = pntr_load_image(argv[0]);
    if (image == NULL) {
        return pntr_script_error(script, "could not load %s", argv[0]);
    }
    pntr_draw_image(script->image, image, x, y);
    pntr_unload_image(image);
    return NULL;
}

// Image commands

static const char* _pntr_script_screenshot(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int scale = (argc > 1) ? pntr_script_int(script, argv[1], "scale") : 1;
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    if (scale <= 0) {
        return "scale must be positive";
    }

    pntr_image* image = script->image;
    if (scale > 1) {
        image = pntr_image_scale(script->image, (float)scale, (float)scale, PNTR_FILTER_NEARESTNEIGHBOR);
        if (image == NULL) {
            return "could not scale the image";
        }
    }
    bool saved = pntr_save_image(image, argv[0]);
    if (image != script->image) {
        pntr_unload_image(image);
    }
    return saved ? NULL : pntr_script_error(script, "could not save %s", argv[0]);
}

static const char* _pntr_script_ascii(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int columns = (argc > 0) ? pntr_script_int(script, argv[0], "columns") : 80;
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    if (columns <= 0 || columns >= PNTR_SCRIPT_LINE_LENGTH) {
        return "columns must be positive, and fit on a line";
    }

    // Characters are about twice as tall as they are wide.
    int rows = columns * script->image->height / script->image->width / 2;
    if (rows <= 0) {
        rows = 1;
    }
    pntr_image* scaled = pntr_image_resize(script->image, columns, rows, PNTR_FILTER_BILINEAR);
    if (scaled == NULL) {
        return "could not scale the image";
    }
    unsigned char* gray = (unsigned char*)pntr_image_to_pixelformat(scaled, NULL, PNTR_PIXELFORMAT_GRAYSCALE);
    pntr_unload_image(scaled);
    if (gray == NULL) {
        return "could not convert the image";
    }

    const char* characters = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
    char line[PNTR_SCRIPT_LINE_LENGTH];
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < columns; x++) {
            line[x] = characters[gray[y * columns + x] * 69 / 255];
        }
        line[columns] = '\0';
        pntr_script_output(script, line);
    }
    pntr_unload_memory(gray);
    return NULL;
}

/**
 * Whether `assert image` ignores the pixel.
 */
static bool _pntr_script_is_ignored(pntr_script* script, int x, int y) {
    for (int i = 0; i < script->ignoredCount; i++) {
        pntr_rectangle area = script->ignored[i];
        if (x >= area.x && y >= area.y && x < area.x + area.width && y < area.y + area.height) {
            return true;
        }
    }
    return false;
}

static const char* _pntr_script_ignore(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)text;
    pntr_rectangle area;
    area.x = pntr_script_int(script, argv[0], "x");
    area.y = pntr_script_int(script, argv[1], "y");
    area.width = pntr_script_int(script, argv[2], "width");
    area.height = pntr_script_int(script, argv[3], "height");
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    if (script->ignoredCount >= PNTR_SCRIPT_MAX_IGNORED) {
        return pntr_script_error(script, "can only ignore %d areas", PNTR_SCRIPT_MAX_IGNORED);
    }
    script->ignored[script->ignoredCount++] = area;
    return NULL;
}

static const char* _pntr_script_ignore_none(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)argv;
    (void)text;
    script->ignoredCount = 0;
    return NULL;
}

static const char* _pntr_script_assert_image(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int tolerance = (argc > 1) ? pntr_script_int(script, argv[1], "tolerance") : 0;
    const char* diffFileName = (argc > 2) ? argv[2] : NULL;
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }

    if (script->update) {
        return pntr_save_image(script->image, argv[0]) ? NULL : pntr_script_error(script, "could not save %s", argv[0]);
    }

    pntr_image* expected = pntr_load_image(argv[0]);
    if (expected == NULL) {
        return pntr_script_error(script, "could not load %s", argv[0]);
    }
    if (expected->width != script->image->width || expected->height != script->image->height) {
        const char* error = pntr_script_error(script, "%s is %dx%d, not %dx%d", argv[0], expected->width, expected->height, script->image->width, script->image->height);
        pntr_unload_image(expected);
        return error;
    }

    pntr_image* diff = (diffFileName != NULL) ? pntr_gen_image_color(expected->width, expected->height, PNTR_BLACK) : NULL;
    int different = 0;
    for (int y = 0; y < expected->height; y++) {
        for (int x = 0; x < expected->width; x++) {
            pntr_color actual = pntr_image_get_color(script->image, x, y);
            if (_pntr_script_is_ignored(script, x, y)) {
                if (diff != NULL) {
                    pntr_draw_point(diff, x, y, pntr_new_color(0, 0, 96, 255));
                }
            }
            else if (!_pntr_script_colors_match(actual, pntr_image_get_color(expected, x, y), tolerance)) {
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
    return (different > 0) ? pntr_script_error(script, "%d pixels differ", different) : NULL;
}

static const char* _pntr_script_assert_pixel(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int x = pntr_script_int(script, argv[0], "x");
    int y = pntr_script_int(script, argv[1], "y");
    pntr_color expected = pntr_script_color(script, argv[2], "color");
    int tolerance = (argc > 3) ? pntr_script_int(script, argv[3], "tolerance") : 0;
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    if (x < 0 || y < 0 || x >= script->image->width || y >= script->image->height) {
        return pntr_script_error(script, "%d %d is outside of the %dx%d image", x, y, script->image->width, script->image->height);
    }

    pntr_color actual = pntr_image_get_color(script->image, x, y);
    if (!_pntr_script_colors_match(actual, expected, tolerance)) {
        return pntr_script_error(script, "pixel is #%02x%02x%02x%02x", actual.rgba.r, actual.rgba.g, actual.rgba.b, actual.rgba.a);
    }
    return NULL;
}

static const char* _pntr_script_resize(pntr_script* script, int argc, char** argv, const char* text) {
    (void)text;
    int width = pntr_script_int(script, argv[0], "width");
    int height = pntr_script_int(script, argv[1], "height");
    pntr_color fill = (argc > 2) ? pntr_script_color(script, argv[2], "color") : PNTR_BLANK;
    if (pntr_script_get_error(script) != NULL) {
        return NULL;
    }
    if (width <= 0 || height <= 0) {
        return "width and height must be positive";
    }

    // The canvas is resized in place, so the image stays the same pointer.
    if (!pntr_image_resize_canvas(script->image, width, height, 0, 0, fill)) {
        return pntr_script_error(script, "could not resize to %dx%d", width, height);
    }
    return NULL;
}

static const char* _pntr_script_size(pntr_script* script) {
    return pntr_script_format(script, "%d %d", script->image->width, script->image->height);
}

PNTR_SCRIPT_API pntr_script* pntr_load_script(pntr_image* image) {
    pntr_script* script = (pntr_script*)pntr_load_memory(sizeof(pntr_script));
    if (script == NULL) {
        return NULL;
    }
    memset(script, 0, sizeof(pntr_script));
    script->image = image;
    script->output = _pntr_script_output_stdout;

    // Script
    pntr_script_add_command(script, "help [command]", "List the commands, or the ones that start with the name.", _pntr_script_help);
    pntr_script_add_command(script, "echo <text>", "Reply with the text.", _pntr_script_echo);
    pntr_script_add_command(script, "include <file>", "Run the commands in another file, relative to this one.", _pntr_script_include);
    pntr_script_add_command(script, "quit", "Stop running commands.", _pntr_script_quit);

    // Drawing
    pntr_script_add_command(script, "clear <color>", "Fill the image with a color.", _pntr_script_clear);
    pntr_script_add_command(script, "pixel <x> <y> <color>", "Draw a pixel.", _pntr_script_pixel);
    pntr_script_add_command(script, "rect <x> <y> <width> <height> <color> [thickness]", "Draw a rectangle outline.", _pntr_script_rect);
    pntr_script_add_command(script, "fillrect <x> <y> <width> <height> <color>", "Draw a filled rectangle.", _pntr_script_fillrect);
    pntr_script_add_command(script, "line <x1> <y1> <x2> <y2> <color> [thickness]", "Draw a line.", _pntr_script_line);
    pntr_script_add_command(script, "polyline <color> [thickness] <x1> <y1> <x2> <y2> ...", "Draw connected lines.", _pntr_script_polyline);
    pntr_script_add_command(script, "circle <x> <y> <radius> <color>", "Draw a circle outline.", _pntr_script_circle);
    pntr_script_add_command(script, "fillcircle <x> <y> <radius> <color>", "Draw a filled circle.", _pntr_script_fillcircle);
    pntr_script_add_command(script, "arc <x> <y> <radius> <start> <end> <color> [thickness]", "Draw an arc, in degrees clockwise from the right.", _pntr_script_arc);
    pntr_script_add_command(script, "triangle <x1> <y1> <x2> <y2> <x3> <y3> <color> [thickness]", "Draw a triangle outline.", _pntr_script_triangle);
    pntr_script_add_command(script, "filltriangle <x1> <y1> <x2> <y2> <x3> <y3> <color>", "Draw a filled triangle.", _pntr_script_filltriangle);
    pntr_script_add_command(script, "polygon <color> [thickness] <x1> <y1> <x2> <y2> <x3> <y3> ...", "Draw a polygon outline.", _pntr_script_polygon);
    pntr_script_add_command(script, "fillpolygon <color> <x1> <y1> <x2> <y2> <x3> <y3> ...", "Draw a filled polygon.", _pntr_script_fillpolygon);
    pntr_script_add_command(script, "ellipse <x> <y> <radiusX> <radiusY> <color> [thickness]", "Draw an ellipse outline.", _pntr_script_ellipse);
    pntr_script_add_command(script, "fillellipse <x> <y> <radiusX> <radiusY> <color>", "Draw a filled ellipse.", _pntr_script_fillellipse);
    pntr_script_add_command(script, "roundrect <x> <y> <width> <height> <radius> <color> [thickness]", "Draw a rounded rectangle outline.", _pntr_script_roundrect);
    pntr_script_add_command(script, "fillroundrect <x> <y> <width> <height> <radius> <color>", "Draw a filled rounded rectangle.", _pntr_script_fillroundrect);
    pntr_script_add_command(script, "gradient <x> <y> <width> <height> <topLeft> <topRight> <bottomLeft> <bottomRight>", "Draw a rectangle blending between its corner colors.", _pntr_script_gradient);
    pntr_script_add_command(script, "text <x> <y> <color> <text>", "Draw text.", _pntr_script_text);
    pntr_script_add_command(script, "font <file> [size]", "Use a TTF font at a size, a BMFont image with its characters, or default.", _pntr_script_font);
    pntr_script_add_command(script, "image <file> <x> <y>", "Draw an image file.", _pntr_script_image);

    // Image
    pntr_script_add_command(script, "screenshot <file> [scale]", "Save the image, optionally scaled up.", _pntr_script_screenshot);
    pntr_script_add_command(script, "ascii [columns]", "Print the image as ASCII art.", _pntr_script_ascii);
    pntr_script_add_command(script, "assert image <file> [tolerance] [diff]", "Fail if the image doesn't match the file, optionally saving a diff.", _pntr_script_assert_image);
    pntr_script_add_command(script, "assert pixel <x> <y> <color> [tolerance]", "Fail if the pixel isn't the color.", _pntr_script_assert_pixel);
    pntr_script_add_command(script, "ignore <x> <y> <width> <height>", "Have assert image ignore an area, like a clock.", _pntr_script_ignore);
    pntr_script_add_command(script, "ignore none", "Stop ignoring areas.", _pntr_script_ignore_none);
    pntr_script_add_command(script, "size <width> <height> [color]", "Resize the canvas, keeping the image at the top left, and filling any new space with the color.", _pntr_script_resize);
    pntr_script_add_value(script, "size", "assert size <width> <height>", "The image's width and height.", _pntr_script_size);

    return script;
}

PNTR_SCRIPT_API void pntr_unload_script(pntr_script* script) {
    if (script == NULL) {
        return;
    }
    pntr_unload_font(script->defaultFont);
    pntr_unload_font(script->loadedFont);
    for (int i = 0; i < script->commandCount; i++) {
        pntr_unload_memory(script->commands[i].ownedName);
    }
    pntr_unload_memory(script->commands);
    pntr_unload_memory(script);
}

#ifdef __cplusplus
}
#endif

#endif  // PNTR_SCRIPT_IMPLEMENTATION_ONCE
#endif  // PNTR_SCRIPT_IMPLEMENTATION
