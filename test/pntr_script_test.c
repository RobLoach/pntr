#define UNIT_TEST_PREFIX ""
#define UNIT_STATIC
#include "unit.h"

#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_IMPLEMENTATION
#include "../pntr.h"

#define PNTR_SCRIPT_IMPLEMENTATION
#include "../pntr_script.h"

/**
 * Everything a script output, one line after another.
 */
static char output[8192];

/**
 * Collects a script's output into output, rather than printing it.
 */
static void test_output(pntr_script* script, const char* line) {
    (void)script;
    size_t length = strlen(output);
    snprintf(output + length, sizeof(output) - length, "%s\n", line);
}

/**
 * Creates a script for a test, with a fresh 32x16 black image and collected output.
 */
static pntr_script* test_script(void) {
    output[0] = '\0';
    pntr_script* script = pntr_load_script(pntr_gen_image_color(32, 16, PNTR_BLACK));
    script->output = test_output;
    return script;
}

static void test_unload(pntr_script* script) {
    pntr_unload_image(script->image);
    pntr_unload_script(script);
}

static int test_calls = 0;

static const char* test_say(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argc;
    (void)argv;
    test_calls++;
    pntr_script_reply(script, "say %s", text);
    return NULL;
}

static const char* test_say_hello(pntr_script* script, int argc, char** argv, const char* text) {
    (void)argv;
    pntr_script_reply(script, "hello %s (%d)", text, argc);
    return NULL;
}

static int test_score = 42;

static const char* test_get_score(pntr_script* script) {
    return pntr_script_format(script, "%d", test_score);
}

MODULE(pntr_script, {
    IT("pntr_load_script(), pntr_unload_script()", {
        pntr_script* script = test_script();
        NEQUALS(script, NULL);
        GREATER(script->commandCount, 20);
        test_unload(script);
        pntr_unload_script(NULL);
    });

    IT("pntr_script_run_line()", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run_line(script, "echo hello world"), true);
        EQUALS(pntr_script_run_line(script, "   # A comment"), true);
        EQUALS(pntr_script_run_line(script, ""), true);
        EQUALS(pntr_script_run_line(script, "bogus"), false);
        STREQUALS(output, "ok hello world\nerror: unknown command \"bogus\", see help\n");
        EQUALS(script->failed, true);
        test_unload(script);
    });

    IT("pntr_script_run() and errors", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run(script, "rect 1 2\nrect 1 2 x 4 red\npixel 0 0 nocolor\nfillrect 0 0 4 4 #12345\n"), false);
        STREQUALS(output,
            "error: usage: rect <x> <y> <width> <height> <color> [thickness]\n"
            "error: width must be a whole number, got \"x\"\n"
            "error: color must be a color like red or #ff0000, got \"nocolor\"\n"
            "error: color must be a color like red or #ff0000, got \"#12345\"\n");
        test_unload(script);
    });

    IT("drawing commands", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run(script,
            "clear #102030\n"
            "pixel 1 1 red\n"
            "fillrect 4 4 2 2 #00ff0080\n"
            "rect 10 0 6 6 white 2\n"
            "line 0 15 31 15 blue 1\n"
            "circle 24 8 3 yellow\n"
            "fillcircle 24 8 1 orange\n"
            "polyline pink 20 1 30 1 30 4\n"
            "arc 8 8 4 0 180 purple\n"), true);
        EQUALS(pntr_image_get_color(script->image, 0, 2).value, pntr_new_color(0x10, 0x20, 0x30, 255).value);
        EQUALS(pntr_image_get_color(script->image, 1, 1).value, PNTR_RED.value);
        EQUALS(pntr_image_get_color(script->image, 11, 1).value, PNTR_WHITE.value);
        EQUALS(pntr_image_get_color(script->image, 5, 15).value, PNTR_BLUE.value);
        EQUALS(pntr_image_get_color(script->image, 24, 8).value, PNTR_ORANGE.value);
        EQUALS(pntr_image_get_color(script->image, 30, 3).value, PNTR_PINK.value);
        // The arc goes from its start, through the bottom, to its end.
        EQUALS(pntr_image_get_color(script->image, 12, 8).value, PNTR_PURPLE.value);
        EQUALS(pntr_image_get_color(script->image, 8, 12).value, PNTR_PURPLE.value);
        EQUALS(pntr_image_get_color(script->image, 4, 8).value, PNTR_PURPLE.value);

        // The green rectangle is blended, as it's half transparent.
        pntr_color blended = pntr_image_get_color(script->image, 4, 4);
        GREATER(blended.rgba.g, 0x20);
        LESSER(blended.rgba.g, 0xff);
        test_unload(script);
    });

    IT("text", {
        pntr_script* script = test_script();

        // The text is everything after the color, so a single word is drawn too.
        EQUALS(pntr_script_run_line(script, "text 2 2 white Hi"), true);
        int white = 0;
        for (int y = 0; y < script->image->height; y++) {
            for (int x = 0; x < script->image->width; x++) {
                if (pntr_image_get_color(script->image, x, y).value == PNTR_WHITE.value) {
                    white++;
                }
            }
        }
        GREATER(white, 10);
        test_unload(script);
    });

    IT("assert pixel, get size, assert size", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run(script,
            "pixel 2 3 #ff0000\n"
            "assert pixel 2 3 #ff0000\n"
            "assert pixel 2 3 #fe0101 1\n"
            "get size\n"
            "assert size 32 16\n"), true);
        EQUALS(pntr_script_run(script,
            "assert pixel 2 3 white\n"
            "assert pixel 40 3 white\n"
            "assert size 1 2\n"), false);
        STREQUALS(output,
            "ok\nok\nok\nok 32 16\nok\n"
            "error: pixel is #ff0000ff\n"
            "error: 40 3 is outside of the 32x16 image\n"
            "error: size is 32 16\n");
        test_unload(script);
    });

    IT("size", {
        pntr_script* script = test_script();
        pntr_image* image = script->image;
        EQUALS(pntr_script_run(script,
            "pixel 0 0 red\n"
            "size 40 20\n"
            "assert size 40 20\n"
            "assert pixel 0 0 #e62937\n"
            "assert pixel 39 19 #00000000\n"
            "size 50 30 white\n"
            "assert pixel 49 29 white\n"
            "size 8 4\n"
            "get size\n"), true);

        // The image is resized in place, keeping the pixels at the top left.
        EQUALS(script->image, image);
        EQUALS(image->width, 8);
        EQUALS(image->height, 4);
        EQUALS(pntr_image_get_color(image, 0, 0).value, PNTR_RED.value);

        output[0] = '\0';
        EQUALS(pntr_script_run(script, "size 0 10\nsize 10\nsize 10 x\nsize 10 10 nocolor\n"), false);
        STREQUALS(output,
            "error: width and height must be positive\n"
            "error: usage: size <width> <height> [color]\n"
            "error: height must be a whole number, got \"x\"\n"
            "error: color must be a color like red or #ff0000, got \"nocolor\"\n");
        EQUALS(image->width, 8);
        test_unload(script);
    });

    IT("screenshot, assert image", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run(script,
            "pixel 0 0 red\n"
            "screenshot pntr_script_test.png\n"
            "screenshot pntr_script_test_2x.png 2\n"
            "assert image pntr_script_test.png\n"), true);
        pntr_image* scaled = pntr_load_image("pntr_script_test_2x.png");
        NEQUALS(scaled, NULL);
        EQUALS(scaled->width, 64);
        pntr_unload_image(scaled);

        // Two pixels differ, and the diff shows them.
        output[0] = '\0';
        EQUALS(pntr_script_run(script,
            "pixel 0 0 blue\npixel 1 0 white\n"
            "assert image pntr_script_test.png 0 pntr_script_test_diff.png\n"
            "assert image pntr_script_test_missing.png\n"), false);
        STREQUALS(output, "ok\nok\nerror: 2 pixels differ\nerror: could not load pntr_script_test_missing.png\n");
        pntr_image* diff = pntr_load_image("pntr_script_test_diff.png");
        NEQUALS(diff, NULL);
        EQUALS(pntr_image_get_color(diff, 1, 0).value, PNTR_MAGENTA.value);
        pntr_unload_image(diff);

        // With update, the image is saved as the reference instead.
        script->update = true;
        EQUALS(pntr_script_run_line(script, "assert image pntr_script_test.png"), true);
        script->update = false;
        EQUALS(pntr_script_run_line(script, "assert image pntr_script_test.png"), true);
        test_unload(script);

        remove("pntr_script_test.png");
        remove("pntr_script_test_2x.png");
        remove("pntr_script_test_diff.png");
    });

    IT("ascii", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run(script, "clear white\nfillrect 0 0 16 16 black\nascii 8\n"), true);
        STREQUALS(output, "ok\nok\n    $$$$\n    $$$$\nok\n");
        test_unload(script);
    });

    IT("pntr_script_add_command()", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_add_command(script, "say <text>", "Say something.", test_say), true);
        EQUALS(pntr_script_add_command(script, "say hello [name]", "Say hello.", test_say_hello), true);
        EQUALS(pntr_script_add_command(script, "<nameless>", "No name.", test_say), false);

        // The longest name wins, and the text is everything after it.
        EQUALS(pntr_script_run(script, "say hi there\nsay hello   Rob Loach\nsay\n"), false);
        STREQUALS(output, "ok say hi there\nok hello Rob Loach (2)\nerror: usage: say <text>\n");
        EQUALS(test_calls, 1);

        // Replacing, finding, and removing.
        NEQUALS(pntr_script_get_command(script, "say hello"), NULL);
        EQUALS(pntr_script_remove_command(script, "say hello"), true);
        EQUALS(pntr_script_remove_command(script, "say hello"), false);
        EQUALS(pntr_script_get_command(script, "say hello"), NULL);
        EQUALS(pntr_script_remove_command(script, "screenshot"), true);
        EQUALS(pntr_script_run_line(script, "screenshot nothing.png"), false);
        test_unload(script);
    });

    IT("pntr_script_add_value()", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_add_value(script, "score", "assert score <score>", "The score.", test_get_score), true);
        EQUALS(pntr_script_run(script, "get score\nassert score 42\n"), true);
        test_score = 7;
        EQUALS(pntr_script_run(script, "assert score 42\nassert score\n"), false);
        STREQUALS(output, "ok 42\nok\nerror: score is 7\nerror: usage: assert score <score>\n");

        // Replacing a value unloads the name it owned.
        EQUALS(pntr_script_add_value(script, "score", "assert score <score>", "The score.", test_get_score), true);
        EQUALS(pntr_script_remove_command(script, "get score"), true);
        test_unload(script);
    });

    IT("help", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run(script, "help assert\nhelp nothing\n"), false);
        STREQUALS(output,
            "assert image <file> [tolerance] [diff] - Fail if the image doesn't match the file, optionally saving a diff.\n"
            "assert pixel <x> <y> <color> [tolerance] - Fail if the pixel isn't the color.\n"
            "assert size <width> <height> - The image's width and height.\n"
            "ok\n"
            "error: unknown command \"nothing\"\n");
        test_unload(script);
    });

    IT("pntr_script_run_file(), include", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_run_file(script, "resources/script.txt"), false);
        STREQUALS(output, "ok\nok\nok\nok\nerror: resources/script.txt:5: unknown command \"bogus\", see help\n");
        EQUALS(pntr_image_get_color(script->image, 1, 1).value, PNTR_RED.value);
        EQUALS(script->fileName, NULL);

        output[0] = '\0';
        EQUALS(pntr_script_run_file(script, "resources/missing.txt"), false);
        STREQUALS(output, "error: could not open resources/missing.txt\n");

        // Includes stop nesting.
        output[0] = '\0';
        EQUALS(pntr_script_run_file(script, "resources/script_recursive.txt"), false);
        EQUALS(script->includeDepth, 0);
        NEQUALS(strstr(output, "resources/script_recursive.txt:2: includes are nested too deeply"), NULL);
        test_unload(script);
    });

    IT("failFast, quit", {
        pntr_script* script = test_script();
        script->failFast = true;
        EQUALS(pntr_script_run(script, "echo one\nbogus\necho two\n"), false);
        STREQUALS(output, "ok one\nerror: unknown command \"bogus\", see help\n");
        EQUALS(script->stopped, true);
        EQUALS(pntr_script_run_line(script, "echo three"), false);
        test_unload(script);

        script = test_script();
        EQUALS(pntr_script_run(script, "echo one\nquit\necho two\n"), true);
        STREQUALS(output, "ok one\nok\n");
        test_unload(script);
    });

    IT("pntr_script_int(), pntr_script_float(), pntr_script_color()", {
        pntr_script* script = test_script();
        EQUALS(pntr_script_int(script, "-12", "x"), -12);
        EQUALS(pntr_script_float(script, "1.5", "angle"), 1.5f);
        EQUALS(pntr_script_color(script, "#ff000080", "color").value, pntr_new_color(255, 0, 0, 128).value);
        EQUALS(pntr_script_color(script, "skyblue", "color").value, PNTR_SKYBLUE.value);
        EQUALS(pntr_script_get_error(script), NULL);

        EQUALS(pntr_script_int(script, "1.5", "x"), 0);
        STREQUALS(pntr_script_get_error(script), "x must be a whole number, got \"1.5\"");

        // Only the first error is kept.
        EQUALS(pntr_script_float(script, NULL, "angle"), 0.0f);
        STREQUALS(pntr_script_get_error(script), "x must be a whole number, got \"1.5\"");
        test_unload(script);
    });

    IT("pntr_script_path()", {
        pntr_script* script = test_script();
        STREQUALS(pntr_script_path(script, "a.txt"), "a.txt");
        script->fileName = "tests/scripts/main.txt";
        STREQUALS(pntr_script_path(script, "a.txt"), "tests/scripts/a.txt");
        STREQUALS(pntr_script_path(script, "/tmp/a.txt"), "/tmp/a.txt");
        script->fileName = NULL;
        test_unload(script);
    });
})

int main(void) {
    UNIT_CREATE("pntr_script");
    UNIT_MODULE(pntr_script);
    return UNIT_RUN();
}
