/**
 * pntr_tcl: Runs Tcl scripts that draw on, check and save an image, with pntr_tcl.
 *
 *     pntr_tcl [--size=WIDTHxHEIGHT] [--update] [file.tcl ...]
 *
 * With no files, the script is read from stdin. The image starts blank, at 256x256 unless
 * --size says otherwise, and the size command can change it. With --update, assert image saves
 * the image as the reference. The exit code is 1 when a script fails, after printing where.
 *
 *     pntr_tcl --size=200x200 face.tcl
 *     printf 'clear red\nscreenshot red.png\n' | pntr_tcl
 */
#include <stdio.h> // fread(), fprintf()
#include <stdlib.h> // strtol(), malloc()
#include <string.h> // strncmp()

#define PNTR_ENABLE_DEFAULT_FONT
#define PNTR_ENABLE_TTF
#define PNTR_IMPLEMENTATION
#include "../pntr.h"

#define PNTR_TCL_IMPLEMENTATION
#include "../extensions/pntr_tcl.h"

/**
 * Reads all of stdin, to free with free().
 */
static char* read_stdin(void) {
    size_t length = 0;
    size_t capacity = 4096;
    char* text = (char*)malloc(capacity);
    while (text != NULL) {
        length += fread(text + length, 1, capacity - length - 1, stdin);
        if (length + 1 < capacity) {
            break;
        }
        capacity *= 2;
        char* grown = (char*)realloc(text, capacity);
        if (grown == NULL) {
            free(text);
            return NULL;
        }
        text = grown;
    }
    if (text != NULL) {
        text[length] = '\0';
    }
    return text;
}

int main(int argc, char* argv[]) {
    int width = 256;
    int height = 256;
    bool update = false;
    int files = 0;
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "--size=", 7) == 0) {
            char* end = NULL;
            width = (int)strtol(argv[i] + 7, &end, 10);
            height = (end != NULL && *end == 'x') ? (int)strtol(end + 1, &end, 10) : 0;
            if (width <= 0 || height <= 0 || end == NULL || *end != '\0') {
                fprintf(stderr, "pntr_tcl: --size must be like 200x100\n");
                return 1;
            }
        }
        else if (strcmp(argv[i], "--update") == 0) {
            update = true;
        }
        else if (strcmp(argv[i], "--help") == 0) {
            printf("pntr_tcl [--size=WIDTHxHEIGHT] [--update] [file.tcl ...]\n");
            return 0;
        }
        else {
            files++;
        }
    }

    pntr_image* image = pntr_gen_image_color(width, height, PNTR_BLANK);
    pntr_tcl* tcl = (image != NULL) ? pntr_load_tcl(image) : NULL;
    if (tcl == NULL) {
        fprintf(stderr, "pntr_tcl: %s\n", pntr_get_error());
        pntr_unload_image(image);
        return 1;
    }
    tcl->update = update;

    bool succeeded = true;
    if (files > 0) {
        for (int i = 1; i < argc && succeeded; i++) {
            if (strncmp(argv[i], "--", 2) != 0) {
                succeeded = pntr_tcl_eval_file(tcl, argv[i]);
            }
        }
    }
    else {
        char* script = read_stdin();
        succeeded = script != NULL && pntr_tcl_eval(tcl, script);
        free(script);
    }

    if (!succeeded) {
        fflush(stdout);
        fprintf(stderr, "%s\n", pntr_tcl_error(tcl));
    }
    pntr_unload_tcl(tcl);
    pntr_unload_image(image);
    return succeeded ? 0 : 1;
}
