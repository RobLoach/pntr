/**
 * pntr_script: Runs pntr_script commands on an image, from files or stdin.
 *
 *     pntr_script [--size=WIDTHxHEIGHT] [--fail-fast] [--update] [file ...]
 *
 * With no files, commands are read from stdin. The image starts blank, at 256x256 unless
 * --size says otherwise, and the size command can change it. The exit code is 1 if any
 * command failed.
 *
 *     pntr_script --size=200x200 face.txt
 *     printf 'clear red\nscreenshot red.png\n' | pntr_script
 */
#include <stdio.h> // fgets(), fprintf()
#include <stdlib.h> // strtol()
#include <string.h> // strncmp()

#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_ENABLE_TTF
#define PNTR_IMPLEMENTATION
#include "../pntr.h"

#define PNTR_SCRIPT_IMPLEMENTATION
#include "../pntr_script.h"

int main(int argc, char* argv[]) {
    int width = 256;
    int height = 256;
    bool failFast = false;
    bool update = false;
    int files = 0;
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "--size=", 7) == 0) {
            char* end = NULL;
            width = (int)strtol(argv[i] + 7, &end, 10);
            height = (end != NULL && *end == 'x') ? (int)strtol(end + 1, &end, 10) : 0;
            if (width <= 0 || height <= 0 || end == NULL || *end != '\0') {
                fprintf(stderr, "pntr_script: --size must be like 200x100\n");
                return 1;
            }
        }
        else if (strcmp(argv[i], "--fail-fast") == 0) {
            failFast = true;
        }
        else if (strcmp(argv[i], "--update") == 0) {
            update = true;
        }
        else if (strcmp(argv[i], "--help") == 0) {
            printf("pntr_script [--size=WIDTHxHEIGHT] [--fail-fast] [--update] [file ...]\n");
            return 0;
        }
        else {
            files++;
        }
    }

    pntr_image* image = pntr_gen_image_color(width, height, PNTR_BLANK);
    pntr_script* script = pntr_load_script(image);
    if (image == NULL || script == NULL) {
        fprintf(stderr, "pntr_script: %s\n", pntr_get_error());
        pntr_unload_image(image);
        return 1;
    }
    script->failFast = failFast;
    script->update = update;

    if (files > 0) {
        for (int i = 1; i < argc && !script->stopped; i++) {
            if (strncmp(argv[i], "--", 2) != 0) {
                pntr_script_run_file(script, argv[i]);
            }
        }
    }
    else {
        char line[PNTR_SCRIPT_LINE_LENGTH];
        while (!script->stopped && fgets(line, sizeof(line), stdin) != NULL) {
            script->line++;
            pntr_script_run_line(script, line);
        }
    }

    bool failed = script->failed;
    pntr_unload_script(script);
    pntr_unload_image(image);
    return failed ? 1 : 0;
}
