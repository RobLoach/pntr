/*
 * MicroTCL.h - Single-header Tcl subset for C99
 *
 * Website:
 *   https://github.com/robloach/MicroTCL
 *
 * Usage:
 *   In exactly one C source file, define the implementation before including:
 *
 *     #define MICROTCL_IMPLEMENTATION
 *     #include "MicroTCL.h"
 *
 *   In all other files, just include the header normally:
 *
 *     #include "MicroTCL.h"
 *
 * License:
 *   MicroTCL: Single-header C99 library for a subset of the Tcl language
 *   Copyright (C) 2026 Rob Loach (https://robloach.net)
 *
 *   This software is provided 'as-is', without any express or implied
 *   warranty.  In no event will the authors be held liable for any damages
 *   arising from the use of this software.
 *
 *   Permission is granted to anyone to use this software for any purpose,
 *   including commercial applications, and to alter it and redistribute it
 *   freely, subject to the following restrictions:
 *
 *   1. The origin of this software must not be misrepresented; you must not
 *       claim that you wrote the original software. If you use this software
 *       in a product, an acknowledgment in the product documentation would be
 *       appreciated but is not required.
 *   2. Altered source versions must be plainly marked as such, and must not be
 *       misrepresented as being the original software.
 *   3. This notice may not be removed or altered from any source distribution.
 */

#ifndef MICROTCL_H_
#define MICROTCL_H_

#include <stddef.h> /* size_t */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup MicroTCL MicroTCL
 * @{
 *
 * MicroTCL evaluates a subset of the [Tcl](https://www.tcl-lang.org/) language from strings, for
 * applications to script and extend with their own commands.
 *
 * @code
 * TCL* tcl = TCL_Init();
 * if (TCL_Eval(tcl, "proc square {n} {expr {$n * $n}}; square 12") == TCL_OK) {
 *     printf("%s\n", TCL_GetResult(tcl)); // 144
 * }
 * TCL_Quit(tcl);
 * @endcode
 *
 * The syntax follows [Tcl's rules](https://www.tcl-lang.org/man/tcl8.6/TclCmd/Tcl.htm):
 * commands separated by newlines and semicolons, words separated by whitespace, `{braces}`
 * without substitution, `"quotes"` with substitution, `$variables` and `${variables}`,
 * `$name(index)` elements, `[command substitution]`, backslash sequences, and `#` comments.
 *
 * The built-in commands are `append`, `break`, `catch`, `concat`, `continue`, `error`, `eval`,
 * `expr`, `for`, `foreach`, `global`, `if`, `incr`, `info exists`, `join`, `lappend`, `lindex`,
 * `list`, `llength`, `lrange`, `proc`, `puts`, `return`, `set`, `split`, `string`, `unset`
 * and `while`. `string` has `compare`, `equal`, `first`, `index`, `last`, `length`, `match`,
 * `range`, `repeat`, `tolower`, `toupper`, `trim`, `trimleft` and `trimright`.
 *
 * `expr` has the arithmetic, comparison, bitwise, logical and `?:` operators, `eq`, `ne`,
 * `in`, `ni`, and the functions `abs`, `bool`, `double`, `int`, `max`, `min` and `round`, where
 * `double` gives a float.
 *
 * It differs from Tcl in that:
 * - Whole numbers are ints, and wrap around rather than growing. Other numbers are floats.
 * - Strings are bytes, so `string length` counts bytes rather than characters.
 * - Arrays are variables named like `name(index)`, without the `array` command.
 * - `**` only takes whole exponents, and there are no other math functions, like `sqrt`.
 * - There's no `{*}`, namespaces, `upvar`, `uplevel`, `switch`, `format`, `regexp`, or `dict`.
 * - Expression syntax errors are reported more simply.
 */

/**
 * The major version of MicroTCL.
 *
 * @see MICROTCL_VERSION
 */
#define MICROTCL_MAJOR_VERSION 0

/**
 * The minor version of MicroTCL.
 *
 * @see MICROTCL_VERSION
 */
#define MICROTCL_MINOR_VERSION 2

/**
 * The micro/patch version of MicroTCL.
 *
 * @see MICROTCL_VERSION
 */
#define MICROTCL_MICRO_VERSION 0

/**
 * Combines a major, minor and micro version into a single integer.
 */
#define MICROTCL_VERSIONNUM(X, Y, Z) ((X) * 1000000 + (Y) * 1000 + (Z))

/**
 * The version of MicroTCL, as an integer.
 */
#define MICROTCL_VERSION MICROTCL_VERSIONNUM(MICROTCL_MAJOR_VERSION, MICROTCL_MINOR_VERSION, MICROTCL_MICRO_VERSION)

/**
 * Checks if MicroTCL is at least the given version.
 */
#define MICROTCL_VERSION_ATLEAST(X, Y, Z) (MICROTCL_VERSION >= MICROTCL_VERSIONNUM(X, Y, Z))

#ifndef MICROTCL_API
/**
 * How the public functions are declared. Define as `static` to keep them in one file.
 */
#define MICROTCL_API
#endif

/**
 * An interpreter, which holds the commands, variables and result of evaluating scripts.
 *
 * @see TCL_Init()
 * @see TCL_Quit()
 */
typedef struct TCL TCL;

/**
 * The result of evaluating a script or running a command, in the same order as Tcl's.
 */
typedef enum TCL_Result {
    TCL_OK = 0,       /**< Succeeded. The result is the value. */
    TCL_ERROR = 1,    /**< Failed. The result is the error message. */
    TCL_RETURN = 2,   /**< `return` was called. */
    TCL_BREAK = 3,    /**< `break` was called. */
    TCL_CONTINUE = 4  /**< `continue` was called. */
} TCL_Result;

/**
 * A command that scripts can call.
 *
 * @param tcl the interpreter running the command.
 * @param argc how many words the command was called with, including its name.
 * @param argv the words, with argv[0] being the command's name.
 * @param userdata the pointer given to TCL_CreateCommand().
 * @returns TCL_OK with TCL_SetResult() for a value, or TCL_Error() for an error.
 * @see TCL_CreateCommand()
 */
typedef TCL_Result (*TCL_CommandFunc)(TCL* tcl, int argc, const char* argv[], void* userdata);

/**
 * Called when a command is deleted or replaced, or when the interpreter is closed, to free its userdata.
 *
 * @param userdata the pointer given to TCL_CreateCommand().
 */
typedef void (*TCL_DeleteFunc)(void* userdata);

/**
 * Where `puts` writes its output.
 *
 * @param tcl the interpreter running `puts`.
 * @param text the text to output, which isn't NUL-terminated.
 * @param length how many bytes of text there are.
 * @param userdata the pointer given to TCL_SetOutput().
 * @see TCL_SetOutput()
 */
typedef void (*TCL_OutputFunc)(TCL* tcl, const char* text, size_t length, void* userdata);

/**
 * Where `gets` reads its input, a line at a time, like fgets().
 *
 * @param tcl the interpreter running `gets`.
 * @param buffer where to read to, which doesn't need to be NUL-terminated.
 * @param size the most bytes to read.
 * @param userdata the pointer given to TCL_SetInput().
 * @returns how many bytes were read, ending with a newline when the line fits, or 0 at the end
 *          of the input. Longer lines are read with more calls.
 * @see TCL_SetInput()
 */
typedef size_t (*TCL_InputFunc)(TCL* tcl, char* buffer, size_t size, void* userdata);

/**
 * Get the version of MicroTCL that is linked against.
 *
 * @returns the version number, as MICROTCL_VERSIONNUM(major, minor, micro).
 */
MICROTCL_API int TCL_GetVersion(void);

/**
 * Create an interpreter, with the built-in commands.
 *
 * @returns a new interpreter, or NULL if out of memory. Close it with TCL_Quit().
 * @see TCL_Quit()
 */
MICROTCL_API TCL* TCL_Init(void);

/**
 * Close an interpreter, freeing its commands and variables.
 *
 * @param tcl the interpreter to close. NULL is ignored.
 * @see TCL_Init()
 */
MICROTCL_API void TCL_Quit(TCL* tcl);

/**
 * Evaluate a script.
 *
 * @param tcl the interpreter to evaluate the script in.
 * @param script the script, as a NUL-terminated string.
 * @returns TCL_OK with the result of the last command, or TCL_ERROR with the error message.
 *          Get either with TCL_GetResult().
 * @see TCL_GetResult()
 * @see TCL_GetErrorLine()
 */
MICROTCL_API TCL_Result TCL_Eval(TCL* tcl, const char* script);

/**
 * Evaluate an expression, like the `expr` command.
 *
 * @param tcl the interpreter to evaluate the expression in.
 * @param expression the expression, like "$x * 2 + 1".
 * @returns TCL_OK with the value as the result, or TCL_ERROR.
 */
MICROTCL_API TCL_Result TCL_EvalExpr(TCL* tcl, const char* expression);

/**
 * Get the result of the last evaluation or command, or its error message.
 *
 * @param tcl the interpreter.
 * @returns the result, which stays valid until the next evaluation or result change.
 */
MICROTCL_API const char* TCL_GetResult(TCL* tcl);

/**
 * Get the line, within the script given to TCL_Eval(), of the command that failed.
 *
 * When a command evaluates another script with TCL_Eval(), like a command that loads and runs a
 * file, an error within that script keeps its line from that script.
 *
 * @param tcl the interpreter.
 * @returns the line number, starting at 1, or 0 if there was no error.
 */
MICROTCL_API int TCL_GetErrorLine(TCL* tcl);

/**
 * Set the result of a command.
 *
 * @param tcl the interpreter.
 * @param text the result, which is copied. NULL sets an empty result.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetResult(TCL* tcl, const char* text);

/**
 * Set the result of a command, formatted like printf().
 *
 * @param tcl the interpreter.
 * @param format the printf() style format.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetResultf(TCL* tcl, const char* format, ...);

/**
 * Set the result of a command to a whole number.
 *
 * @code
 * int value;
 * if (TCL_ParseInt(tcl, argv[1], &value) != TCL_OK) {
 *     return TCL_ERROR;
 * }
 * return TCL_SetResultInt(tcl, value * 2);
 * @endcode
 *
 * @param tcl the interpreter.
 * @param value the number.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetResultInt(TCL* tcl, int value);

#ifndef MICROTCL_NO_FLOAT
/**
 * Set the result of a command to a float, written the shortest way that reads back as the same
 * float, like "0.1" or "1.0", as Tcl does.
 *
 * @param tcl the interpreter.
 * @param value the number.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetResultFloat(TCL* tcl, float value);
#endif

/**
 * Set the result of a command to a boolean, as "1" or "0".
 *
 * @param tcl the interpreter.
 * @param value the boolean, where anything but 0 is true.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetResultBoolean(TCL* tcl, int value);

/**
 * Set an error message, formatted like printf(), to return from a command.
 *
 * @code
 * return TCL_Error(tcl, "expected a color but got \"%s\"", argv[1]);
 * @endcode
 *
 * @param tcl the interpreter.
 * @param format the printf() style format.
 * @returns TCL_ERROR.
 */
MICROTCL_API TCL_Result TCL_Error(TCL* tcl, const char* format, ...);

/**
 * Set Tcl's error message for a command given the wrong number of arguments.
 *
 * @code
 * if (argc != 2) {
 *     return TCL_WrongArgs(tcl, "hello name"); // wrong # args: should be "hello name"
 * }
 * @endcode
 *
 * @param tcl the interpreter.
 * @param usage how to call the command.
 * @returns TCL_ERROR.
 */
MICROTCL_API TCL_Result TCL_WrongArgs(TCL* tcl, const char* usage);

/**
 * Add a command, replacing any command with the same name.
 *
 * @code
 * static TCL_Result Hello(TCL* tcl, int argc, const char* argv[], void* userdata) {
 *     (void)userdata;
 *     if (argc != 2) {
 *         return TCL_WrongArgs(tcl, "hello name");
 *     }
 *     return TCL_SetResultf(tcl, "Hello, %s!", argv[1]);
 * }
 *
 * TCL_CreateCommand(tcl, "hello", Hello, NULL, NULL);
 * @endcode
 *
 * @param tcl the interpreter.
 * @param name the command's name.
 * @param func the function that runs the command.
 * @param userdata a pointer handed to the function.
 * @param deleteFunc called with the userdata when the command is deleted or replaced, or NULL.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_CreateCommand(TCL* tcl, const char* name, TCL_CommandFunc func, void* userdata, TCL_DeleteFunc deleteFunc);

/**
 * Delete a command.
 *
 * @param tcl the interpreter.
 * @param name the command's name.
 * @returns true if the command was found and deleted.
 */
MICROTCL_API int TCL_DeleteCommand(TCL* tcl, const char* name);

/**
 * Get a variable's value, in the current procedure or globally.
 *
 * @param tcl the interpreter.
 * @param name the variable's name, like "x" or "colors(red)".
 * @returns the value, or NULL if the variable doesn't exist.
 */
MICROTCL_API const char* TCL_GetVar(TCL* tcl, const char* name);

/**
 * Set a variable, in the current procedure or globally.
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value the value, which is copied.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetVar(TCL* tcl, const char* name, const char* value);

/**
 * Set a variable to a whole number, like TCL_SetVar().
 *
 * @code
 * TCL_SetVarInt(tcl, "score", 100);
 * @endcode
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value the number.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetVarInt(TCL* tcl, const char* name, int value);

#ifndef MICROTCL_NO_FLOAT
/**
 * Set a variable to a float, like TCL_SetVar(), written as TCL_SetResultFloat() does.
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value the number.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetVarFloat(TCL* tcl, const char* name, float value);
#endif

/**
 * Get a variable as a whole number, like TCL_ParseInt() with TCL_GetVar().
 *
 * @code
 * int score;
 * if (TCL_GetVarInt(tcl, "score", &score) == TCL_OK) {
 *     printf("%d\n", score);
 * }
 * @endcode
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value where to put the number.
 * @returns TCL_OK, or TCL_ERROR with "can't read ...: no such variable" or "expected integer but
 *          got ...".
 */
MICROTCL_API TCL_Result TCL_GetVarInt(TCL* tcl, const char* name, int* value);

#ifndef MICROTCL_NO_FLOAT
/**
 * Get a variable as a float, like TCL_ParseFloat() with TCL_GetVar().
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value where to put the number.
 * @returns TCL_OK, or TCL_ERROR with "can't read ...: no such variable" or "expected
 *          floating-point number but got ...".
 */
MICROTCL_API TCL_Result TCL_GetVarFloat(TCL* tcl, const char* name, float* value);
#endif

/**
 * Set a variable to a boolean, as "1" or "0", like TCL_SetVar().
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value the boolean, where anything but 0 is true.
 * @returns TCL_OK, or TCL_ERROR if out of memory.
 */
MICROTCL_API TCL_Result TCL_SetVarBoolean(TCL* tcl, const char* name, int value);

/**
 * Get a variable as a boolean, like TCL_ParseBoolean() with TCL_GetVar().
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @param value where to put the boolean, as 1 or 0.
 * @returns TCL_OK, or TCL_ERROR with "can't read ...: no such variable" or "expected boolean
 *          value but got ...".
 */
MICROTCL_API TCL_Result TCL_GetVarBoolean(TCL* tcl, const char* name, int* value);

/**
 * Delete a variable, in the current procedure or globally.
 *
 * @param tcl the interpreter.
 * @param name the variable's name.
 * @returns true if the variable existed.
 */
MICROTCL_API int TCL_UnsetVar(TCL* tcl, const char* name);

/**
 * Parse a whole number, like "42", "-7" or "0x1f", setting an error on failure.
 *
 * @param tcl the interpreter, for the error message.
 * @param text the text to parse.
 * @param value where to put the number.
 * @returns TCL_OK, or TCL_ERROR with "expected integer but got ...".
 */
MICROTCL_API TCL_Result TCL_ParseInt(TCL* tcl, const char* text, int* value);

#ifndef MICROTCL_NO_FLOAT
/**
 * Parse a number into a float, like "1.5" or "2", setting an error on failure.
 *
 * @param tcl the interpreter, for the error message.
 * @param text the text to parse.
 * @param value where to put the number.
 * @returns TCL_OK, or TCL_ERROR with "expected floating-point number but got ...".
 */
MICROTCL_API TCL_Result TCL_ParseFloat(TCL* tcl, const char* text, float* value);
#endif

/**
 * Parse a boolean, like "1", "0", "true", "no" or "on", setting an error on failure.
 *
 * @param tcl the interpreter, for the error message.
 * @param text the text to parse.
 * @param value where to put the boolean, as 1 or 0.
 * @returns TCL_OK, or TCL_ERROR with "expected boolean value but got ...".
 */
MICROTCL_API TCL_Result TCL_ParseBoolean(TCL* tcl, const char* text, int* value);

/**
 * Get the result as a whole number, like TCL_ParseInt() with TCL_GetResult().
 *
 * @code
 * int value;
 * if (TCL_EvalExpr(tcl, "6 * 7") == TCL_OK && TCL_GetResultInt(tcl, &value) == TCL_OK) {
 *     printf("%d\n", value); // 42
 * }
 * @endcode
 *
 * @param tcl the interpreter.
 * @param value where to put the number.
 * @returns TCL_OK, or TCL_ERROR with "expected integer but got ...".
 */
MICROTCL_API TCL_Result TCL_GetResultInt(TCL* tcl, int* value);

#ifndef MICROTCL_NO_FLOAT
/**
 * Get the result as a float, like TCL_ParseFloat() with TCL_GetResult().
 *
 * @param tcl the interpreter.
 * @param value where to put the number.
 * @returns TCL_OK, or TCL_ERROR with "expected floating-point number but got ...".
 */
MICROTCL_API TCL_Result TCL_GetResultFloat(TCL* tcl, float* value);
#endif

/**
 * Get the result as a boolean, like TCL_ParseBoolean() with TCL_GetResult().
 *
 * @param tcl the interpreter.
 * @param value where to put the boolean, as 1 or 0.
 * @returns TCL_OK, or TCL_ERROR with "expected boolean value but got ...".
 */
MICROTCL_API TCL_Result TCL_GetResultBoolean(TCL* tcl, int* value);

/**
 * Split a Tcl list into its elements.
 *
 * @code
 * int count;
 * char** items = TCL_SplitList(tcl, "a {b c} d", &count);
 * // count is 3, and items[1] is "b c".
 * TCL_Free(items);
 * @endcode
 *
 * @param tcl the interpreter, for the error message.
 * @param list the list.
 * @param count where to put how many elements there are.
 * @returns the elements, in a single allocation to free with TCL_Free(), or NULL on error.
 */
MICROTCL_API char** TCL_SplitList(TCL* tcl, const char* list, int* count);

/**
 * Join strings into a Tcl list, quoting each element as needed.
 *
 * @param count how many strings there are.
 * @param items the strings.
 * @returns the list, to free with TCL_Free(), or NULL if out of memory.
 */
MICROTCL_API char* TCL_MergeList(int count, const char* const* items);

/**
 * Free memory returned by MicroTCL, like from TCL_SplitList() or TCL_MergeList().
 *
 * @param memory the memory to free. NULL is ignored.
 */
MICROTCL_API void TCL_Free(void* memory);

/**
 * Set where `puts` writes its output. Defaults to MICROTCL_OUTPUT.
 *
 * @param tcl the interpreter.
 * @param func the function to output with, or NULL to discard the output.
 * @param userdata a pointer handed to the function.
 */
MICROTCL_API void TCL_SetOutput(TCL* tcl, TCL_OutputFunc func, void* userdata);

/**
 * Set where `gets` reads its input. Defaults to MICROTCL_INPUT.
 *
 * @param tcl the interpreter.
 * @param func the function to read with, or NULL for no input, as if it had ended.
 * @param userdata a pointer handed to the function.
 */
MICROTCL_API void TCL_SetInput(TCL* tcl, TCL_InputFunc func, void* userdata);

/**
 * Set a pointer for the application's own use.
 *
 * @param tcl the interpreter.
 * @param userdata the pointer.
 */
MICROTCL_API void TCL_SetUserData(TCL* tcl, void* userdata);

/**
 * Set the most commands that TCL_Eval() or TCL_EvalExpr() can run, to stop a script that runs
 * for too long, like `while {1} {}`. Each call starts counting again.
 *
 * Each time a script is evaluated counts as one too, like a loop's body, so that an empty loop
 * is stopped. Beyond the limit, it fails with "command count limit exceeded", which `catch`
 * doesn't catch.
 *
 * @code
 * TCL_SetCommandLimit(tcl, 100000);
 * @endcode
 *
 * @param tcl the interpreter.
 * @param limit the most commands, or 0 for no limit, which is the default.
 */
MICROTCL_API void TCL_SetCommandLimit(TCL* tcl, int limit);

/**
 * Set how deeply scripts can nest, like a procedure that calls itself, beyond which it fails with
 * "too many nested evaluations (infinite loop?)". Each level uses some of the C stack, so a small
 * stack needs a small limit.
 *
 * @param tcl the interpreter.
 * @param limit the most levels, or 0 for the default, which is MICROTCL_MAX_DEPTH.
 */
MICROTCL_API void TCL_SetDepthLimit(TCL* tcl, int limit);

/**
 * Set the most bytes a string can grow to, like a variable or a result, beyond which it fails as
 * out of memory. It stops a script from using up the memory with one string, like with
 * `string repeat`, but not with many of them.
 *
 * @code
 * TCL_SetStringLimit(tcl, 4096);
 * @endcode
 *
 * @param tcl the interpreter.
 * @param limit the most bytes, or 0 for the default, which is MICROTCL_MAX_STRING.
 */
MICROTCL_API void TCL_SetStringLimit(TCL* tcl, int limit);

/**
 * Get the pointer given to TCL_SetUserData().
 *
 * @param tcl the interpreter.
 * @returns the pointer.
 */
MICROTCL_API void* TCL_GetUserData(TCL* tcl);

#ifdef __DOXYGEN
/**
 * In exactly one C source file, define @c MICROTCL_IMPLEMENTATION before including `MicroTCL.h`.
 *
 * @code
 * #define MICROTCL_IMPLEMENTATION
 * #include "MicroTCL.h"
 * @endcode
 *
 * Before that, the C standard library functions it uses can be replaced:
 *
 * @code
 * #define MICROTCL_MALLOC(size) my_malloc(size)
 * #define MICROTCL_FREE(pointer) my_free(pointer)
 * #define MICROTCL_IMPLEMENTATION
 * #include "MicroTCL.h"
 * @endcode
 *
 * - MICROTCL_MALLOC, MICROTCL_FREE: Memory, from stdlib.h.
 * - MICROTCL_MEMCPY, MICROTCL_MEMCMP, MICROTCL_STRLEN: From string.h.
 * - MICROTCL_VSNPRINTF: Formatting, from stdio.h.
 * - MICROTCL_STRTOF: Parsing floating-point numbers, from stdlib.h.
 * - MICROTCL_FTOA(value, buffer, size): Writing a float, which isn't NaN or infinite, as text that
 *   MICROTCL_STRTOF reads back the same, like "0.1" or "1e+20". MicroTCL adds ".0" to whole numbers,
 *   like Tcl. By default, it's written the shortest way that reads back the same, with
 *   MICROTCL_VSNPRINTF's %e, which some small C libraries, like newlib-nano, leave out unless asked.
 *   The `format` command's %f, %e and %g still use MICROTCL_VSNPRINTF, so with MICROTCL_FTOA and
 *   MICROTCL_NO_FORMAT, MICROTCL_VSNPRINTF doesn't need to support floats.
 * - MICROTCL_OUTPUT(text, length): Where `puts` writes by default, which is stdout.
 * - MICROTCL_INPUT(buffer, size): Where `gets` reads by default, which is stdin. Like
 *   TCL_InputFunc, it reads a line, returning how many bytes it read, or 0 at the end.
 * - MICROTCL_NO_STDIO: `puts` discards its output and `gets` has no input, unless MICROTCL_OUTPUT,
 *   MICROTCL_INPUT, TCL_SetOutput() or TCL_SetInput() say otherwise. stdio.h is left out, so
 *   MICROTCL_VSNPRINTF needs defining too. Without MICROTCL_NO_STDIO, leaving it out takes
 *   defining MICROTCL_VSNPRINTF, MICROTCL_OUTPUT and MICROTCL_INPUT.
 * - INT_MAX, INT_MIN, CHAR_BIT: From limits.h, which is only included when they aren't defined.
 * - MICROTCL_MAX_DEPTH: How deeply scripts can nest, like recursive procedures, unless
 *   TCL_SetDepthLimit() says otherwise. Defaults to 1000.
 * - MICROTCL_MAX_STRING: The most bytes a string can grow to, like a variable or a result, beyond
 *   which it fails as out of memory, unless TCL_SetStringLimit() says otherwise. Defaults to
 *   INT_MAX. Lower it to stop a script from using up the memory with something like
 *   `string repeat`.
 *
 * To make it smaller, these leave parts out:
 *
 * - MICROTCL_NO_FLOAT: Whole numbers only. `expr` treats 1.5 as a string, and TCL_ParseFloat(),
 *   TCL_SetResultFloat(), TCL_GetResultFloat(), TCL_SetVarFloat(), TCL_GetVarFloat() and
 *   MICROTCL_STRTOF aren't needed.
 * - MICROTCL_NO_STRING: Leave out the `string` command.
 * - MICROTCL_NO_LISTS: Leave out the list commands: `concat`, `join`, `lappend`, `lassign`,
 *   `lindex`, `list`, `llength`, `lrange` and `split`. TCL_SplitList() and TCL_MergeList() stay.
 * - MICROTCL_NO_FORMAT: Leave out the `format` command.
 * - MICROTCL_NO_EXPR_FUNCTIONS: Leave out the `expr` functions, like `abs()` and `round()`.
 *
 * @see TCL_Init()
 */
#define MICROTCL_IMPLEMENTATION
#endif /* __DOXYGEN */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* MICROTCL_H_ */

#ifdef MICROTCL_IMPLEMENTATION
#ifndef MICROTCL_IMPLEMENTATION_ONCE
#define MICROTCL_IMPLEMENTATION_ONCE

#include <stdarg.h> /* va_list */

#if !defined(MICROTCL_MALLOC) || !defined(MICROTCL_FREE) || (!defined(MICROTCL_STRTOF) && !defined(MICROTCL_NO_FLOAT))
#include <stdlib.h>
#endif
#ifndef MICROTCL_MALLOC
#define MICROTCL_MALLOC(size) malloc(size)
#endif
#ifndef MICROTCL_FREE
#define MICROTCL_FREE(pointer) free(pointer)
#endif
#if !defined(MICROTCL_STRTOF) && !defined(MICROTCL_NO_FLOAT)
#define MICROTCL_STRTOF(text, end) strtof((text), (end))
#endif

#if !defined(MICROTCL_MEMCPY) || !defined(MICROTCL_MEMCMP) || !defined(MICROTCL_STRLEN)
#include <string.h>
#endif
#ifndef MICROTCL_MEMCPY
#define MICROTCL_MEMCPY(destination, source, size) memcpy((destination), (source), (size))
#endif
#ifndef MICROTCL_MEMCMP
#define MICROTCL_MEMCMP(a, b, size) memcmp((a), (b), (size))
#endif
#ifndef MICROTCL_STRLEN
#define MICROTCL_STRLEN(text) strlen(text)
#endif

#if defined(MICROTCL_NO_STDIO) && !defined(MICROTCL_VSNPRINTF)
#error "MICROTCL_NO_STDIO needs MICROTCL_VSNPRINTF, as vsnprintf() is from stdio.h"
#endif
#if !defined(MICROTCL_VSNPRINTF) || (!defined(MICROTCL_NO_STDIO) && (!defined(MICROTCL_OUTPUT) || !defined(MICROTCL_INPUT)))
#include <stdio.h>
#endif
#ifndef MICROTCL_VSNPRINTF
#define MICROTCL_VSNPRINTF(buffer, size, format, args) vsnprintf((buffer), (size), (format), (args))
#endif
#ifndef MICROTCL_OUTPUT
#ifdef MICROTCL_NO_STDIO
#define MICROTCL_OUTPUT(text, length) ((void)(text), (void)(length))
#else
#define MICROTCL_OUTPUT(text, length) fwrite((text), 1, (length), stdout)
#endif
#endif
#ifndef MICROTCL_INPUT
#ifdef MICROTCL_NO_STDIO
#define MICROTCL_INPUT(buffer, size) ((void)(buffer), (void)(size), (size_t)0)
#else
#define MICROTCL_INPUT(buffer, size) MicroTCL_ReadStdin((buffer), (size))
#define MICROTCL_STDIN
#endif
#endif

#if !defined(INT_MAX) || !defined(INT_MIN) || !defined(CHAR_BIT)
#include <limits.h> /* INT_MAX, INT_MIN, CHAR_BIT */
#endif

#ifndef MICROTCL_MAX_STRING
/**
 * The most bytes a string can grow to, like a variable or a result, beyond which it fails as out
 * of memory. Define it before the implementation to change it, which must be at most INT_MAX.
 *
 * This is the default for each interpreter, which TCL_SetStringLimit() changes.
 *
 * @ingroup MicroTCL
 * @see TCL_SetStringLimit()
 */
#define MICROTCL_MAX_STRING INT_MAX
#endif

#ifndef MICROTCL_MAX_DEPTH
/**
 * How deeply scripts can nest, like a procedure that calls itself, beyond which it fails with
 * "too many nested evaluations (infinite loop?)". Define it before the implementation to change
 * it. Each level uses some of the C stack, so a small stack needs a small limit.
 *
 * This is the default for each interpreter, which TCL_SetDepthLimit() changes.
 *
 * @ingroup MicroTCL
 * @see TCL_SetDepthLimit()
 */
#define MICROTCL_MAX_DEPTH 1000
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* A growable string. */
typedef struct MicroTCL_String {
    char* data;
    size_t length;
    size_t capacity;
    size_t limit; /* The most bytes it can grow to, or 0 for MICROTCL_MAX_STRING. */
} MicroTCL_String;

/* A variable. A variable made by `global` links to the global variable of the same name. */
typedef struct MicroTCL_Var {
    char* name;
    char* value; /* NULL when the variable doesn't exist yet, like a global not yet set. */
    struct MicroTCL_Var* link;
    struct MicroTCL_Var* next;
} MicroTCL_Var;

/* The variables of the global scope, or of a procedure call. */
typedef struct MicroTCL_Frame {
    MicroTCL_Var* vars;
    struct MicroTCL_Frame* parent;
} MicroTCL_Frame;

/* A procedure, kept alive while it runs even if it's redefined. */
typedef struct MicroTCL_Proc {
    char* name;
    char* args;
    char* body;
    int references;
} MicroTCL_Proc;

typedef struct MicroTCL_Command {
    char* name;
    TCL_CommandFunc func;
    void* userdata;
    TCL_DeleteFunc deleteFunc;
    struct MicroTCL_Command* next;
} MicroTCL_Command;

struct TCL {
    MicroTCL_Command* commands;
    MicroTCL_Frame global;
    MicroTCL_Frame* frame;
    MicroTCL_String result;
    int depth;
    int depthLimit; /* How deeply scripts can nest. */
    size_t stringLimit; /* The most bytes a string can grow to, or 0 for MICROTCL_MAX_STRING. */
    int commandLimit; /* The most commands to run, or 0 for no limit. */
    int commandCount; /* The commands run since TCL_Eval() or TCL_EvalExpr() was called. */
    const char* script; /* The script given to TCL_Eval(), for the error line. */
    const char* text; /* The script being parsed, which is the same as script for its error line. */
    int errorLine;
    TCL_OutputFunc output;
    void* outputUserData;
    TCL_InputFunc input;
    void* inputUserData;
    void* userdata;
};

/* An empty string, which can grow as far as the interpreter allows, or MICROTCL_MAX_STRING without one. */
static MicroTCL_String MicroTCL_StringNew(TCL* tcl) {
    MicroTCL_String string;
    string.data = NULL;
    string.length = 0;
    string.capacity = 0;
    string.limit = (tcl != NULL) ? tcl->stringLimit : 0;
    return string;
}

/* Characters */

static int MicroTCL_IsSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\v' || c == '\f';
}

static int MicroTCL_IsDigit(char c) {
    return c >= '0' && c <= '9';
}

static int MicroTCL_IsAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static int MicroTCL_IsVarChar(char c) {
    return MicroTCL_IsAlpha(c) || MicroTCL_IsDigit(c) || c == '_';
}

static char MicroTCL_ToLower(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

#ifndef MICROTCL_NO_STRING
static char MicroTCL_ToUpper(char c) {
    return (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
}
#endif

static int MicroTCL_HexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int MicroTCL_StrEqual(const char* a, const char* b) {
    size_t length = MICROTCL_STRLEN(a);
    return length == MICROTCL_STRLEN(b) && MICROTCL_MEMCMP(a, b, length) == 0;
}

static int MicroTCL_StrCompare(const char* a, const char* b) {
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

static char* MicroTCL_StrDup(const char* text, size_t length) {
    char* copy = (char*)MICROTCL_MALLOC(length + 1);
    if (copy != NULL) {
        MICROTCL_MEMCPY(copy, text, length);
        copy[length] = '\0';
    }
    return copy;
}

/* Memory */

/*
 * Moves memory to a new, larger block, copying the bytes in use. A new string block starts as ""
 * for an empty string.
 */
static void* MicroTCL_Realloc(void* memory, size_t used, size_t size) {
    char* grown = (char*)MICROTCL_MALLOC(size);
    if (grown == NULL) {
        return NULL;
    }
    grown[0] = '\0';
    if (memory != NULL && used > 0) {
        MICROTCL_MEMCPY(grown, memory, used);
    }
    MICROTCL_FREE(memory);
    return grown;
}

/* Strings */

static int MicroTCL_StringReserve(MicroTCL_String* string, size_t extra) {
    // Fails rather than letting a huge size wrap around and pass the check, or pass the limit.
    size_t limit = (string->limit > 0) ? string->limit : (size_t)MICROTCL_MAX_STRING;
    if (extra > (size_t)-1 - string->length - 1 || string->length + extra > limit) {
        return 0;
    }
    size_t needed = string->length + extra + 1;
    if (needed <= string->capacity) {
        return 1;
    }
    size_t capacity = (string->capacity > 0) ? string->capacity : 32;
    while (capacity < needed) {
        capacity = (capacity > (size_t)-1 / 2) ? needed : capacity * 2;
    }
    char* data = (char*)MicroTCL_Realloc(string->data, (string->data != NULL) ? string->length + 1 : 0, capacity);
    if (data == NULL) {
        return 0;
    }
    string->data = data;
    string->capacity = capacity;
    return 1;
}

static int MicroTCL_StringAppend(MicroTCL_String* string, const char* text, size_t length) {
    if (!MicroTCL_StringReserve(string, length)) {
        return 0;
    }
    if (length > 0) {
        MICROTCL_MEMCPY(string->data + string->length, text, length);
    }
    string->length += length;
    string->data[string->length] = '\0';
    return 1;
}

static int MicroTCL_StringAppendChar(MicroTCL_String* string, char c) {
    return MicroTCL_StringAppend(string, &c, 1);
}

static int MicroTCL_StringAppendText(MicroTCL_String* string, const char* text) {
    return MicroTCL_StringAppend(string, text, MICROTCL_STRLEN(text));
}

static void MicroTCL_StringClear(MicroTCL_String* string) {
    string->length = 0;
    if (string->data != NULL) {
        string->data[0] = '\0';
    }
}

static void MicroTCL_StringFree(MicroTCL_String* string) {
    MICROTCL_FREE(string->data);
    string->data = NULL;
    string->length = 0;
    string->capacity = 0;
}

/* The string's text, which is "" when nothing has been appended. */
static const char* MicroTCL_StringText(const MicroTCL_String* string) {
    return (string->data != NULL) ? string->data : "";
}

/* Takes the string's memory, leaving it empty. */
static char* MicroTCL_StringTake(MicroTCL_String* string) {
    char* data = string->data;
    if (data == NULL) {
        data = MicroTCL_StrDup("", 0);
    }
    string->data = NULL;
    string->length = 0;
    string->capacity = 0;
    return data;
}

/* Appends a Unicode character as UTF-8, or U+FFFD when it isn't one. */
static int MicroTCL_StringAppendUtf8(MicroTCL_String* string, unsigned long code) {
    char bytes[4];
    size_t length = 0;
    if (code > 0x10FFFF) {
        code = 0xFFFD;
    }
    if (code < 0x80) {
        bytes[length++] = (char)code;
    }
    else if (code < 0x800) {
        bytes[length++] = (char)(0xC0 | (code >> 6));
    }
    else if (code < 0x10000) {
        bytes[length++] = (char)(0xE0 | (code >> 12));
    }
    else {
        bytes[length++] = (char)(0xF0 | (code >> 18));
        bytes[length++] = (char)(0x80 | ((code >> 12) & 0x3F));
    }
    if (code >= 0x800) {
        bytes[length++] = (char)(0x80 | ((code >> 6) & 0x3F));
    }
    if (code >= 0x80) {
        bytes[length++] = (char)(0x80 | (code & 0x3F));
    }
    return MicroTCL_StringAppend(string, bytes, length);
}

/* Results */

static TCL_Result MicroTCL_OutOfMemory(TCL* tcl) {
    MicroTCL_StringClear(&tcl->result);
    if (MicroTCL_StringAppendText(&tcl->result, "out of memory")) {
        return TCL_ERROR;
    }
    return TCL_ERROR;
}

static TCL_Result MicroTCL_SetResultLength(TCL* tcl, const char* text, size_t length) {
    // The result itself, like TCL_SetResult(tcl, TCL_GetResult(tcl)), which clearing would lose.
    if (text == tcl->result.data && text != NULL && length <= tcl->result.length) {
        tcl->result.length = length;
        tcl->result.data[length] = '\0';
        return TCL_OK;
    }
    MicroTCL_StringClear(&tcl->result);
    if (!MicroTCL_StringAppend(&tcl->result, text, length)) {
        return MicroTCL_OutOfMemory(tcl);
    }
    return TCL_OK;
}

static TCL_Result MicroTCL_SetResultV(TCL* tcl, const char* format, va_list args) {
    if (tcl == NULL || format == NULL) {
        return TCL_ERROR;
    }
    va_list copy;
    va_copy(copy, args);
    int length = MICROTCL_VSNPRINTF(NULL, 0, format, copy);
    va_end(copy);
    if (length < 0) {
        return TCL_SetResult(tcl, format);
    }

    // Formatted apart from the result, as the arguments can be the result itself, like
    // TCL_Error(tcl, "failed: %s", TCL_GetResult(tcl)).
    char buffer[128];
    if ((size_t)length < sizeof(buffer)) {
        MICROTCL_VSNPRINTF(buffer, sizeof(buffer), format, args);
        return MicroTCL_SetResultLength(tcl, buffer, (size_t)length);
    }
    MicroTCL_String formatted = MicroTCL_StringNew(tcl);
    if (!MicroTCL_StringReserve(&formatted, (size_t)length)) {
        return MicroTCL_OutOfMemory(tcl);
    }
    MICROTCL_VSNPRINTF(formatted.data, (size_t)length + 1, format, args);
    formatted.length = (size_t)length;
    MicroTCL_StringFree(&tcl->result);
    tcl->result = formatted;
    return TCL_OK;
}

MICROTCL_API int TCL_GetVersion(void) {
    return MICROTCL_VERSION;
}

MICROTCL_API const char* TCL_GetResult(TCL* tcl) {
    return (tcl != NULL) ? MicroTCL_StringText(&tcl->result) : "";
}

MICROTCL_API int TCL_GetErrorLine(TCL* tcl) {
    return (tcl != NULL) ? tcl->errorLine : 0;
}

MICROTCL_API TCL_Result TCL_SetResult(TCL* tcl, const char* text) {
    if (tcl == NULL) {
        return TCL_ERROR;
    }
    if (text == NULL) {
        text = "";
    }
    return MicroTCL_SetResultLength(tcl, text, MICROTCL_STRLEN(text));
}

MICROTCL_API TCL_Result TCL_SetResultf(TCL* tcl, const char* format, ...) {
    va_list args;
    va_start(args, format);
    TCL_Result result = MicroTCL_SetResultV(tcl, format, args);
    va_end(args);
    return result;
}

MICROTCL_API TCL_Result TCL_Error(TCL* tcl, const char* format, ...) {
    va_list args;
    va_start(args, format);
    MicroTCL_SetResultV(tcl, format, args);
    va_end(args);
    return TCL_ERROR;
}

MICROTCL_API void TCL_Free(void* memory) {
    MICROTCL_FREE(memory);
}

MICROTCL_API void TCL_SetOutput(TCL* tcl, TCL_OutputFunc func, void* userdata) {
    if (tcl != NULL) {
        tcl->output = func;
        tcl->outputUserData = userdata;
    }
}

MICROTCL_API void TCL_SetUserData(TCL* tcl, void* userdata) {
    if (tcl != NULL) {
        tcl->userdata = userdata;
    }
}

MICROTCL_API void* TCL_GetUserData(TCL* tcl) {
    return (tcl != NULL) ? tcl->userdata : NULL;
}

static void MicroTCL_DefaultOutput(TCL* tcl, const char* text, size_t length, void* userdata) {
    (void)tcl;
    (void)userdata;
    MICROTCL_OUTPUT(text, length);
}

MICROTCL_API void TCL_SetInput(TCL* tcl, TCL_InputFunc func, void* userdata) {
    if (tcl != NULL) {
        tcl->input = func;
        tcl->inputUserData = userdata;
    }
}

#ifdef MICROTCL_STDIN
/* Reads a line from stdin, or as much of it as fits. */
static size_t MicroTCL_ReadStdin(char* buffer, size_t size) {
    if (size < 2 || fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    return MICROTCL_STRLEN(buffer);
}
#endif

static size_t MicroTCL_DefaultInput(TCL* tcl, char* buffer, size_t size, void* userdata) {
    (void)tcl;
    (void)userdata;
    return MICROTCL_INPUT(buffer, size);
}

/* Variables */

static MicroTCL_Var* MicroTCL_FindVar(MicroTCL_Frame* frame, const char* name) {
    for (MicroTCL_Var* var = frame->vars; var != NULL; var = var->next) {
        if (MicroTCL_StrEqual(var->name, name)) {
            return var;
        }
    }
    return NULL;
}

/* Finds a variable in the current frame, following `global` links, optionally creating it. */
static MicroTCL_Var* MicroTCL_LookupVar(TCL* tcl, const char* name, int create) {
    MicroTCL_Var* var = MicroTCL_FindVar(tcl->frame, name);
    if (var == NULL && create) {
        var = (MicroTCL_Var*)MICROTCL_MALLOC(sizeof(MicroTCL_Var));
        if (var == NULL) {
            return NULL;
        }
        var->name = MicroTCL_StrDup(name, MICROTCL_STRLEN(name));
        if (var->name == NULL) {
            MICROTCL_FREE(var);
            return NULL;
        }
        var->value = NULL;
        var->link = NULL;
        var->next = tcl->frame->vars;
        tcl->frame->vars = var;
    }
    while (var != NULL && var->link != NULL) {
        var = var->link;
    }
    return var;
}

static void MicroTCL_FreeVars(MicroTCL_Frame* frame) {
    MicroTCL_Var* var = frame->vars;
    while (var != NULL) {
        MicroTCL_Var* next = var->next;
        MICROTCL_FREE(var->name);
        MICROTCL_FREE(var->value);
        MICROTCL_FREE(var);
        var = next;
    }
    frame->vars = NULL;
}

MICROTCL_API const char* TCL_GetVar(TCL* tcl, const char* name) {
    if (tcl == NULL || name == NULL) {
        return NULL;
    }
    MicroTCL_Var* var = MicroTCL_LookupVar(tcl, name, 0);
    return (var != NULL) ? var->value : NULL;
}

MICROTCL_API TCL_Result TCL_SetVar(TCL* tcl, const char* name, const char* value) {
    if (tcl == NULL || name == NULL) {
        return TCL_ERROR;
    }
    MicroTCL_Var* var = MicroTCL_LookupVar(tcl, name, 1);
    if (var == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    char* copy = MicroTCL_StrDup(value != NULL ? value : "", value != NULL ? MICROTCL_STRLEN(value) : 0);
    if (copy == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    MICROTCL_FREE(var->value);
    var->value = copy;
    return TCL_OK;
}

MICROTCL_API int TCL_UnsetVar(TCL* tcl, const char* name) {
    if (tcl == NULL || name == NULL) {
        return 0;
    }

    // A local variable, or the link to a global one, is removed from the frame.
    MicroTCL_Var** link = &tcl->frame->vars;
    while (*link != NULL && !MicroTCL_StrEqual((*link)->name, name)) {
        link = &(*link)->next;
    }
    if (*link == NULL) {
        return 0;
    }
    MicroTCL_Var* var = *link;
    MicroTCL_Var* target = var;
    while (target->link != NULL) {
        target = target->link;
    }
    int existed = target->value != NULL;
    if (var->link != NULL || tcl->frame == &tcl->global) {
        // A global variable keeps its place, as procedures that used `global` may link to it.
        MICROTCL_FREE(target->value);
        target->value = NULL;
        return existed;
    }
    *link = var->next;
    MICROTCL_FREE(var->name);
    MICROTCL_FREE(var->value);
    MICROTCL_FREE(var);
    return existed;
}

/* Commands */

static MicroTCL_Command* MicroTCL_FindCommand(TCL* tcl, const char* name) {
    for (MicroTCL_Command* command = tcl->commands; command != NULL; command = command->next) {
        if (MicroTCL_StrEqual(command->name, name)) {
            return command;
        }
    }
    return NULL;
}

MICROTCL_API TCL_Result TCL_CreateCommand(TCL* tcl, const char* name, TCL_CommandFunc func, void* userdata, TCL_DeleteFunc deleteFunc) {
    if (tcl == NULL || name == NULL || func == NULL) {
        return TCL_ERROR;
    }
    MicroTCL_Command* command = MicroTCL_FindCommand(tcl, name);
    if (command != NULL) {
        if (command->deleteFunc != NULL) {
            command->deleteFunc(command->userdata);
        }
    }
    else {
        command = (MicroTCL_Command*)MICROTCL_MALLOC(sizeof(MicroTCL_Command));
        if (command == NULL) {
            return MicroTCL_OutOfMemory(tcl);
        }
        command->name = MicroTCL_StrDup(name, MICROTCL_STRLEN(name));
        if (command->name == NULL) {
            MICROTCL_FREE(command);
            return MicroTCL_OutOfMemory(tcl);
        }
        command->next = tcl->commands;
        tcl->commands = command;
    }
    command->func = func;
    command->userdata = userdata;
    command->deleteFunc = deleteFunc;
    return TCL_OK;
}

MICROTCL_API int TCL_DeleteCommand(TCL* tcl, const char* name) {
    if (tcl == NULL || name == NULL) {
        return 0;
    }
    MicroTCL_Command** link = &tcl->commands;
    while (*link != NULL && !MicroTCL_StrEqual((*link)->name, name)) {
        link = &(*link)->next;
    }
    if (*link == NULL) {
        return 0;
    }
    MicroTCL_Command* command = *link;
    *link = command->next;
    if (command->deleteFunc != NULL) {
        command->deleteFunc(command->userdata);
    }
    MICROTCL_FREE(command->name);
    MICROTCL_FREE(command);
    return 1;
}

/* Parsing */

static TCL_Result MicroTCL_EvalScript(TCL* tcl, const char* script, int nested, const char** next);
static const char* MicroTCL_SkipBracket(const char* p);

/* Evaluates a [command substitution] at text, which starts with the [, appending its result. */
static TCL_Result MicroTCL_SubstCommand(TCL* tcl, const char** text, MicroTCL_String* out) {
    // Like Tcl, a missing ] is found before anything in the brackets runs.
    if (MicroTCL_SkipBracket(*text) == NULL) {
        return TCL_Error(tcl, "missing close-bracket");
    }
    TCL_Result result = MicroTCL_EvalScript(tcl, *text + 1, 1, text);
    if (result == TCL_OK && !MicroTCL_StringAppend(out, MicroTCL_StringText(&tcl->result), tcl->result.length)) {
        return MicroTCL_OutOfMemory(tcl);
    }
    return result;
}

/* Reads a backslash sequence at text, which starts with the backslash, appending what it means. */
static int MicroTCL_Backslash(const char** text, MicroTCL_String* out) {
    const char* p = *text + 1;
    char c = *p;
    unsigned long code = 0;
    int digits = 0;
    switch (c) {
        case 'a': c = '\a'; p++; break;
        case 'b': c = '\b'; p++; break;
        case 'f': c = '\f'; p++; break;
        case 'n': c = '\n'; p++; break;
        case 'r': c = '\r'; p++; break;
        case 't': c = '\t'; p++; break;
        case 'v': c = '\v'; p++; break;
        case '\0': c = '\\'; break;
        case '\n':
            // A backslash and newline, with the whitespace after it, is a single space.
            p++;
            while (MicroTCL_IsSpace(*p)) {
                p++;
            }
            c = ' ';
            break;
        case 'x':
            p++;
            while (digits < 2 && MicroTCL_HexValue(*p) >= 0) {
                code = code * 16 + (unsigned long)MicroTCL_HexValue(*p++);
                digits++;
            }
            if (digits == 0) {
                c = 'x';
                break;
            }
            c = (char)code;
            break;
        case 'u':
            p++;
            while (digits < 4 && MicroTCL_HexValue(*p) >= 0) {
                code = code * 16 + (unsigned long)MicroTCL_HexValue(*p++);
                digits++;
            }
            if (digits == 0) {
                c = 'u';
                break;
            }
            *text = p;
            return MicroTCL_StringAppendUtf8(out, code);
        default:
            if (c >= '0' && c <= '7') {
                while (digits < 3 && *p >= '0' && *p <= '7') {
                    code = code * 8 + (unsigned long)(*p++ - '0');
                    digits++;
                }
                c = (char)code;
                break;
            }
            p++;
            break;
    }
    *text = p;
    return MicroTCL_StringAppendChar(out, c);
}

/* Reads a variable reference at text, which starts with the $, appending its value. */
static TCL_Result MicroTCL_SubstVar(TCL* tcl, const char** text, MicroTCL_String* out) {
    const char* p = *text + 1;
    MicroTCL_String name = MicroTCL_StringNew(tcl);

    if (*p == '{') {
        const char* start = ++p;
        while (*p != '\0' && *p != '}') {
            p++;
        }
        if (*p != '}') {
            return TCL_Error(tcl, "missing close-brace for variable name");
        }
        if (!MicroTCL_StringAppend(&name, start, (size_t)(p - start))) {
            return MicroTCL_OutOfMemory(tcl);
        }
        p++;
    }
    else {
        const char* start = p;
        while (MicroTCL_IsVarChar(*p) || (p[0] == ':' && p[1] == ':')) {
            p += (p[0] == ':') ? 2 : 1;
        }
        if (p == start) {
            // A lone $ is just a $.
            *text = p;
            return MicroTCL_StringAppendChar(out, '$') ? TCL_OK : MicroTCL_OutOfMemory(tcl);
        }
        if (!MicroTCL_StringAppend(&name, start, (size_t)(p - start))) {
            return MicroTCL_OutOfMemory(tcl);
        }

        // An array element, like $colors(red), whose index is substituted.
        if (*p == '(') {
            if (!MicroTCL_StringAppendChar(&name, '(')) {
                MicroTCL_StringFree(&name);
                return MicroTCL_OutOfMemory(tcl);
            }
            p++;
            while (*p != '\0' && *p != ')') {
                TCL_Result result = TCL_OK;
                if (*p == '$') {
                    result = MicroTCL_SubstVar(tcl, &p, &name);
                }
                else if (*p == '[') {
                    result = MicroTCL_SubstCommand(tcl, &p, &name);
                }
                else if (*p == '\\') {
                    result = MicroTCL_Backslash(&p, &name) ? TCL_OK : MicroTCL_OutOfMemory(tcl);
                }
                else {
                    result = MicroTCL_StringAppendChar(&name, *p++) ? TCL_OK : MicroTCL_OutOfMemory(tcl);
                }
                if (result != TCL_OK) {
                    MicroTCL_StringFree(&name);
                    return result;
                }
            }
            if (*p != ')' || !MicroTCL_StringAppendChar(&name, ')')) {
                MicroTCL_StringFree(&name);
                return (*p != ')') ? TCL_Error(tcl, "missing )") : MicroTCL_OutOfMemory(tcl);
            }
            p++;
        }
    }

    const char* value = TCL_GetVar(tcl, MicroTCL_StringText(&name));
    if (value == NULL) {
        TCL_Error(tcl, "can't read \"%s\": no such variable", MicroTCL_StringText(&name));
        MicroTCL_StringFree(&name);
        return TCL_ERROR;
    }
    MicroTCL_StringFree(&name);
    *text = p;
    return MicroTCL_StringAppendText(out, value) ? TCL_OK : MicroTCL_OutOfMemory(tcl);
}

/* Whether the character ends a word or command. */
static int MicroTCL_IsWordEnd(char c, int nested) {
    return c == '\0' || MicroTCL_IsSpace(c) || c == '\n' || c == ';' || (nested && c == ']');
}

/* Reads one word at text, with its substitutions, into out. */
static TCL_Result MicroTCL_ParseWord(TCL* tcl, const char** text, int nested, MicroTCL_String* out) {
    const char* p = *text;

    // {Braces}, without substitutions.
    if (*p == '{') {
        int depth = 1;
        p++;
        while (*p != '\0') {
            if (*p == '\\' && p[1] == '\n') {
                // A backslash and newline, with the whitespace after it, is still a single space.
                p += 2;
                while (MicroTCL_IsSpace(*p)) {
                    p++;
                }
                if (!MicroTCL_StringAppendChar(out, ' ')) {
                    return MicroTCL_OutOfMemory(tcl);
                }
                continue;
            }
            if (*p == '\\' && p[1] != '\0') {
                if (!MicroTCL_StringAppend(out, p, 2)) {
                    return MicroTCL_OutOfMemory(tcl);
                }
                p += 2;
                continue;
            }
            if (*p == '{') {
                depth++;
            }
            else if (*p == '}' && --depth == 0) {
                break;
            }
            if (!MicroTCL_StringAppendChar(out, *p++)) {
                return MicroTCL_OutOfMemory(tcl);
            }
        }
        if (*p != '}') {
            return TCL_Error(tcl, "missing close-brace");
        }
        p++;
        if (!MicroTCL_IsWordEnd(*p, nested)) {
            return TCL_Error(tcl, "extra characters after close-brace");
        }
        *text = p;
        return TCL_OK;
    }

    // "Quotes", or a bare word, both with substitutions.
    int quoted = *p == '"';
    if (quoted) {
        p++;
    }
    for (;;) {
        if (quoted ? (*p == '"' || *p == '\0') : MicroTCL_IsWordEnd(*p, nested)) {
            break;
        }
        TCL_Result result = TCL_OK;
        if (*p == '$') {
            result = MicroTCL_SubstVar(tcl, &p, out);
        }
        else if (*p == '[') {
            result = MicroTCL_SubstCommand(tcl, &p, out);
        }
        else if (*p == '\\') {
            result = MicroTCL_Backslash(&p, out) ? TCL_OK : MicroTCL_OutOfMemory(tcl);
        }
        else {
            result = MicroTCL_StringAppendChar(out, *p++) ? TCL_OK : MicroTCL_OutOfMemory(tcl);
        }
        if (result != TCL_OK) {
            return result;
        }
    }
    if (quoted) {
        if (*p != '"') {
            return TCL_Error(tcl, "missing \"");
        }
        p++;
        if (!MicroTCL_IsWordEnd(*p, nested)) {
            return TCL_Error(tcl, "extra characters after close-quote");
        }
    }
    *text = p;
    return TCL_OK;
}

/* Skips whitespace within a command, including a backslash and newline. */
static const char* MicroTCL_SkipSpace(const char* p) {
    for (;;) {
        if (MicroTCL_IsSpace(*p)) {
            p++;
        }
        else if (p[0] == '\\' && p[1] == '\n') {
            p += 2;
        }
        else {
            return p;
        }
    }
}

static void MicroTCL_FreeWords(char** words, int count) {
    for (int i = 0; i < count; i++) {
        MICROTCL_FREE(words[i]);
    }
    MICROTCL_FREE(words);
}

/* Calls a command with its words. */
MICROTCL_API void TCL_SetDepthLimit(TCL* tcl, int limit) {
    if (tcl != NULL) {
        tcl->depthLimit = (limit > 0) ? limit : MICROTCL_MAX_DEPTH;
    }
}

MICROTCL_API void TCL_SetStringLimit(TCL* tcl, int limit) {
    if (tcl != NULL) {
        tcl->stringLimit = (limit > 0) ? (size_t)limit : 0;
        tcl->result.limit = tcl->stringLimit;
    }
}

MICROTCL_API void TCL_SetCommandLimit(TCL* tcl, int limit) {
    if (tcl != NULL) {
        tcl->commandLimit = (limit > 0) ? limit : 0;
    }
}

/* Whether the script has run as many commands as TCL_SetCommandLimit() allows. */
static int MicroTCL_LimitExceeded(TCL* tcl) {
    return tcl->commandLimit > 0 && tcl->commandCount > tcl->commandLimit;
}

/* Counts a command, or a script being evaluated, failing beyond TCL_SetCommandLimit(). */
static TCL_Result MicroTCL_CountCommand(TCL* tcl) {
    if (tcl->commandLimit <= 0) {
        return TCL_OK;
    }
    if (tcl->commandCount <= tcl->commandLimit) {
        tcl->commandCount++;
    }
    return MicroTCL_LimitExceeded(tcl) ? TCL_Error(tcl, "command count limit exceeded") : TCL_OK;
}

static TCL_Result MicroTCL_Invoke(TCL* tcl, int argc, char** argv) {
    if (MicroTCL_CountCommand(tcl) != TCL_OK) {
        return TCL_ERROR;
    }
    MicroTCL_Command* command = MicroTCL_FindCommand(tcl, argv[0]);
    if (command == NULL) {
        return TCL_Error(tcl, "invalid command name \"%s\"", argv[0]);
    }
    MicroTCL_StringClear(&tcl->result);
    return command->func(tcl, argc, (const char**)argv, command->userdata);
}

/*
 * Evaluates the commands in a script. When nested, it's a [command substitution], which ends at
 * its ], and next is set to just after it.
 */
static TCL_Result MicroTCL_EvalScript(TCL* tcl, const char* script, int nested, const char** next) {
    if (tcl->depth >= tcl->depthLimit) {
        return TCL_Error(tcl, "too many nested evaluations (infinite loop?)");
    }
    // Counted as a command, so that a loop with nothing in it is stopped.
    if (MicroTCL_CountCommand(tcl) != TCL_OK) {
        return TCL_ERROR;
    }
    tcl->depth++;

    // A [command substitution] is part of the text being parsed, but another script isn't.
    const char* outerText = tcl->text;
    if (!nested) {
        tcl->text = script;
    }

    TCL_Result result = TCL_OK;
    const char* p = script;
    MicroTCL_StringClear(&tcl->result);
    for (;;) {
        // Between commands.
        while (MicroTCL_IsSpace(*p) || *p == '\n' || *p == ';' || (p[0] == '\\' && p[1] == '\n')) {
            p += (*p == '\\') ? 2 : 1;
        }
        if (*p == '\0') {
            if (nested) {
                result = TCL_Error(tcl, "missing close-bracket");
            }
            break;
        }
        if (nested && *p == ']') {
            p++;
            break;
        }

        // A comment, to the end of the line.
        if (*p == '#') {
            while (*p != '\0' && *p != '\n') {
                p += (p[0] == '\\' && p[1] != '\0') ? 2 : 1;
            }
            continue;
        }

        // The words of the command.
        const char* start = p;
        char** words = NULL;
        int count = 0;
        int capacity = 0;
        for (;;) {
            p = MicroTCL_SkipSpace(p);
            if (*p == '\0' || *p == '\n' || *p == ';' || (nested && *p == ']')) {
                break;
            }
            MicroTCL_String word = MicroTCL_StringNew(tcl);
            result = MicroTCL_ParseWord(tcl, &p, nested, &word);
            if (result == TCL_OK && count >= capacity) {
                capacity = (capacity > 0) ? capacity * 2 : 8;
                char** grown = (char**)MicroTCL_Realloc(words, sizeof(char*) * (size_t)count, sizeof(char*) * (size_t)capacity);
                if (grown == NULL) {
                    result = MicroTCL_OutOfMemory(tcl);
                }
                else {
                    words = grown;
                }
            }
            if (result == TCL_OK) {
                words[count] = MicroTCL_StringTake(&word);
                if (words[count] == NULL) {
                    result = MicroTCL_OutOfMemory(tcl);
                }
                else {
                    count++;
                }
            }
            MicroTCL_StringFree(&word);
            if (result != TCL_OK) {
                break;
            }
        }

        if (result == TCL_OK && count > 0) {
            result = MicroTCL_Invoke(tcl, count, words);
        }
        MicroTCL_FreeWords(words, count);

        if (result != TCL_OK) {
            // The line of the failing command, within the script given to TCL_Eval().
            if (result == TCL_ERROR && tcl->errorLine == 0 && tcl->script != NULL && tcl->text == tcl->script) {
                int line = 1;
                for (const char* c = tcl->script; c < start; c++) {
                    line += (*c == '\n') ? 1 : 0;
                }
                tcl->errorLine = line;
            }
            break;
        }
    }

    tcl->text = outerText;
    tcl->depth--;
    if (next != NULL) {
        *next = p;
    }
    return result;
}

MICROTCL_API TCL_Result TCL_Eval(TCL* tcl, const char* script) {
    if (tcl == NULL || script == NULL) {
        return TCL_ERROR;
    }

    // Each evaluation tracks the line in its own script. When a command evaluates another script,
    // like a source command, an error in it keeps its line from that script.
    const char* outerScript = tcl->script;
    if (tcl->depth == 0) {
        tcl->commandCount = 0;
    }
    tcl->script = script;
    tcl->errorLine = 0;
    TCL_Result result = MicroTCL_EvalScript(tcl, script, 0, NULL);
    tcl->script = outerScript;
    if (tcl->depth == 0) {
        if (result == TCL_RETURN) {
            result = TCL_OK;
        }
        else if (result == TCL_BREAK || result == TCL_CONTINUE) {
            result = TCL_Error(tcl, "invoked \"%s\" outside of a loop", (result == TCL_BREAK) ? "break" : "continue");
        }
    }
    return result;
}

/* Numbers */

/* Parses a whole number that fits in an int, allowing whitespace around it, and 0x, 0o and 0b prefixes. */
static int MicroTCL_ParseInt(const char* text, int* value) {
    const char* p = text;
    while (MicroTCL_IsSpace(*p) || *p == '\n') {
        p++;
    }
    int negative = 0;
    if (*p == '+' || *p == '-') {
        negative = *p == '-';
        p++;
    }
    unsigned int base = 10;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
        base = 16;
        p += 2;
    }
    else if (p[0] == '0' && (p[1] == 'o' || p[1] == 'O')) {
        base = 8;
        p += 2;
    }
    else if (p[0] == '0' && (p[1] == 'b' || p[1] == 'B')) {
        base = 2;
        p += 2;
    }
    const char* digits = p;
    unsigned int limit = negative ? 0U - (unsigned int)INT_MIN : (unsigned int)INT_MAX;
    unsigned int result = 0;
    for (;;) {
        int digit = MicroTCL_HexValue(*p);
        if (digit < 0 || (unsigned int)digit >= base) {
            break;
        }
        if (result > (limit - (unsigned int)digit) / base) {
            return 0;
        }
        result = result * base + (unsigned int)digit;
        p++;
    }
    if (p == digits) {
        return 0;
    }
    while (MicroTCL_IsSpace(*p) || *p == '\n') {
        p++;
    }
    if (*p != '\0') {
        return 0;
    }
    // INT_MIN's magnitude doesn't fit in an int, so it's negated as unsigned, then converted back.
    *value = (negative && result > 0) ? -(int)(result - 1U) - 1 : (int)result;
    return 1;
}

#ifndef MICROTCL_NO_FLOAT
/* Parses a floating-point number, allowing whitespace around it. */
static int MicroTCL_ParseFloat(const char* text, float* value) {
    const char* p = text;
    while (MicroTCL_IsSpace(*p) || *p == '\n') {
        p++;
    }
    // Only plain decimal numbers, not strtof()'s hex, infinity or nan.
    const char* c = (*p == '+' || *p == '-') ? p + 1 : p;
    if (!MicroTCL_IsDigit(*c) && !(*c == '.' && MicroTCL_IsDigit(c[1]))) {
        return 0;
    }
    if (c[0] == '0' && (c[1] == 'x' || c[1] == 'X')) {
        return 0;
    }
    char* end = NULL;
    float result = MICROTCL_STRTOF(p, &end);
    if (end == p) {
        return 0;
    }
    while (MicroTCL_IsSpace(*end) || *end == '\n') {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }
    *value = result;
    return 1;
}

#endif

static int MicroTCL_ParseBoolean(const char* text, int* value) {
    int number;
    if (MicroTCL_ParseInt(text, &number)) {
        *value = number != 0;
        return 1;
    }
#ifndef MICROTCL_NO_FLOAT
    float real;
    if (MicroTCL_ParseFloat(text, &real)) {
        *value = real != 0.0f;
        return 1;
    }
#endif
    static const char* const trues[] = {"true", "yes", "on"};
    static const char* const falses[] = {"false", "no", "off"};
    char lower[8];
    size_t length = 0;
    for (; text[length] != '\0'; length++) {
        if (length >= sizeof(lower) - 1) {
            return 0;
        }
        lower[length] = MicroTCL_ToLower(text[length]);
    }
    if (length == 0) {
        return 0;
    }
    lower[length] = '\0';
    for (int i = 0; i < 3; i++) {
        if (MicroTCL_StrEqual(lower, trues[i])) {
            *value = 1;
            return 1;
        }
        if (MicroTCL_StrEqual(lower, falses[i])) {
            *value = 0;
            return 1;
        }
    }
    return 0;
}

MICROTCL_API TCL_Result TCL_ParseInt(TCL* tcl, const char* text, int* value) {
    if (text != NULL && value != NULL && MicroTCL_ParseInt(text, value)) {
        return TCL_OK;
    }
    return TCL_Error(tcl, "expected integer but got \"%s\"", text != NULL ? text : "");
}

#ifndef MICROTCL_NO_FLOAT
MICROTCL_API TCL_Result TCL_ParseFloat(TCL* tcl, const char* text, float* value) {
    int number;
    if (text != NULL && value != NULL) {
        if (MicroTCL_ParseInt(text, &number)) {
            *value = (float)number;
            return TCL_OK;
        }
        if (MicroTCL_ParseFloat(text, value)) {
            if (*value > 3.40282347e38f || *value < -3.40282347e38f) {
                return TCL_Error(tcl, "floating-point value \"%s\" too large for a float", text);
            }
            return TCL_OK;
        }
    }
    return TCL_Error(tcl, "expected floating-point number but got \"%s\"", text != NULL ? text : "");
}

#endif

MICROTCL_API TCL_Result TCL_ParseBoolean(TCL* tcl, const char* text, int* value) {
    if (text != NULL && value != NULL && MicroTCL_ParseBoolean(text, value)) {
        return TCL_OK;
    }
    return TCL_Error(tcl, "expected boolean value but got \"%s\"", text != NULL ? text : "");
}

/* A variable's value for a typed getter, or NULL with an error when there's no such variable. */
static const char* MicroTCL_ReadVar(TCL* tcl, const char* name) {
    const char* text = TCL_GetVar(tcl, name);
    if (text == NULL) {
        TCL_Error(tcl, "can't read \"%s\": no such variable", (name != NULL) ? name : "");
    }
    return text;
}

MICROTCL_API TCL_Result TCL_GetVarBoolean(TCL* tcl, const char* name, int* value) {
    const char* text = MicroTCL_ReadVar(tcl, name);
    return (text != NULL) ? TCL_ParseBoolean(tcl, text, value) : TCL_ERROR;
}

MICROTCL_API TCL_Result TCL_SetVarBoolean(TCL* tcl, const char* name, int value) {
    return TCL_SetVar(tcl, name, value ? "1" : "0");
}

MICROTCL_API TCL_Result TCL_SetResultInt(TCL* tcl, int value) {
    return TCL_SetResultf(tcl, "%d", value);
}

MICROTCL_API TCL_Result TCL_SetResultBoolean(TCL* tcl, int value) {
    return TCL_SetResult(tcl, value ? "1" : "0");
}

/* Formats into a buffer like snprintf(), through the overridable MICROTCL_VSNPRINTF. */
static int MicroTCL_Format(char* buffer, size_t size, const char* format, ...) {
    va_list args;
    va_start(args, format);
    int length = MICROTCL_VSNPRINTF(buffer, size, format, args);
    va_end(args);
    return length;
}

#if !defined(MICROTCL_NO_FLOAT) && !defined(MICROTCL_FTOA)
/* Whether the text reads back as the float. */
static int MicroTCL_ReadsBack(const char* text, float value) {
    return MICROTCL_STRTOF(text, NULL) == value;
}
#endif

#ifndef MICROTCL_NO_FLOAT

/*
 * Formats a float the shortest way that reads back the same, like Tcl: in fixed notation with
 * a . for exponents from -4 to 16, like 1000.0, and in exponent notation otherwise, like 1e+17.
 */
static void MicroTCL_FormatFloat(float value, char* buffer, size_t size) {
    if (value != value) {
        MicroTCL_Format(buffer, size, "NaN");
        return;
    }
    if (value > 3.40282347e38f || value < -3.40282347e38f) {
        MicroTCL_Format(buffer, size, (value > 0) ? "Inf" : "-Inf");
        return;
    }

#ifdef MICROTCL_FTOA
    MICROTCL_FTOA(value, buffer, size);

    // Like Tcl, it always looks like a float, with a . or an exponent, like 3.0 rather than 3.
    size_t written = 0;
    for (; buffer[written] != '\0'; written++) {
        if (buffer[written] == '.' || buffer[written] == 'e' || buffer[written] == 'E') {
            return;
        }
    }
    if (written + 3 <= size) {
        MICROTCL_MEMCPY(buffer + written, ".0", 3);
    }
#else
    // The fewest significant digits that read back the same, which 9 always do. More digits keep
    // reading back once some do, so it's a binary search.
    int fewest = 1;
    int digits = 9;
    while (fewest < digits) {
        int middle = (fewest + digits) / 2;
        MicroTCL_Format(buffer, size, "%.*e", middle - 1, (double)value);
        if (MicroTCL_ReadsBack(buffer, value)) {
            digits = middle;
        }
        else {
            fewest = middle + 1;
        }
    }

    // The digits and the exponent, from the e notation, like -1.25e+03.
    char e[32];
    MicroTCL_Format(e, sizeof(e), "%.*e", digits - 1, (double)value);
    const char* p = e;
    int negative = *p == '-';
    p += negative;
    char significant[16];
    int count = 0;
    for (; *p != '\0' && *p != 'e' && count < (int)sizeof(significant); p++) {
        if (MicroTCL_IsDigit(*p)) {
            significant[count++] = *p;
        }
    }
    int exponent = 0;
    if (*p == 'e') {
        MicroTCL_ParseInt(p + 1, &exponent);
    }

    if (exponent < -4 || exponent > 16) {
        // Tcl writes exponents without leading zeros, like 1e-5 and 1e+17.
        MicroTCL_Format(buffer, size, "%s%c%s%.*se%c%d", negative ? "-" : "", significant[0], (count > 1) ? "." : "",
            count - 1, significant + 1, (exponent < 0) ? '-' : '+', (exponent < 0) ? -exponent : exponent);
        return;
    }

    // Fixed notation from the digits, with zeros after them up to the point, or before them after it.
    char fixed[48];
    size_t length = 0;
    if (negative) {
        fixed[length++] = '-';
    }
    if (exponent < 0) {
        fixed[length++] = '0';
        fixed[length++] = '.';
        for (int i = 1; i < -exponent; i++) {
            fixed[length++] = '0';
        }
        for (int i = 0; i < count; i++) {
            fixed[length++] = significant[i];
        }
    }
    else if (exponent + 1 > count) {
        // Past the digits, it's a whole number, as floats this large are, so it's written exactly
        // rather than padded with zeros, which would read back the same but look wrong.
        MicroTCL_Format(buffer, size, "%.0f.0", (double)value);
        return;
    }
    else {
        for (int i = 0; i <= exponent; i++) {
            fixed[length++] = significant[i];
        }
        fixed[length++] = '.';
        if (exponent + 1 >= count) {
            fixed[length++] = '0';
        }
        for (int i = exponent + 1; i < count; i++) {
            fixed[length++] = significant[i];
        }
    }
    fixed[length] = '\0';
    MicroTCL_Format(buffer, size, "%s", fixed);
#endif
}

MICROTCL_API TCL_Result TCL_SetResultFloat(TCL* tcl, float value) {
    char buffer[32];
    MicroTCL_FormatFloat(value, buffer, sizeof(buffer));
    return TCL_SetResult(tcl, buffer);
}

MICROTCL_API TCL_Result TCL_GetResultFloat(TCL* tcl, float* value) {
    return TCL_ParseFloat(tcl, TCL_GetResult(tcl), value);
}

MICROTCL_API TCL_Result TCL_GetVarFloat(TCL* tcl, const char* name, float* value) {
    const char* text = MicroTCL_ReadVar(tcl, name);
    return (text != NULL) ? TCL_ParseFloat(tcl, text, value) : TCL_ERROR;
}

MICROTCL_API TCL_Result TCL_SetVarFloat(TCL* tcl, const char* name, float value) {
    char buffer[32];
    MicroTCL_FormatFloat(value, buffer, sizeof(buffer));
    return TCL_SetVar(tcl, name, buffer);
}

#endif

MICROTCL_API TCL_Result TCL_GetResultInt(TCL* tcl, int* value) {
    return TCL_ParseInt(tcl, TCL_GetResult(tcl), value);
}

MICROTCL_API TCL_Result TCL_GetResultBoolean(TCL* tcl, int* value) {
    return TCL_ParseBoolean(tcl, TCL_GetResult(tcl), value);
}

MICROTCL_API TCL_Result TCL_GetVarInt(TCL* tcl, const char* name, int* value) {
    const char* text = MicroTCL_ReadVar(tcl, name);
    return (text != NULL) ? TCL_ParseInt(tcl, text, value) : TCL_ERROR;
}

MICROTCL_API TCL_Result TCL_SetVarInt(TCL* tcl, const char* name, int value) {
    char buffer[32];
    MicroTCL_Format(buffer, sizeof(buffer), "%d", value);
    return TCL_SetVar(tcl, name, buffer);
}

MICROTCL_API TCL_Result TCL_WrongArgs(TCL* tcl, const char* usage) {
    return TCL_Error(tcl, "wrong # args: should be \"%s\"", usage);
}

/* Lists */

/*
 * Reads the next element of a list at text into element. found is set to 0 at the end of
 * the list. Elements can be {braced}, "quoted" or bare, like Tcl.
 */
static TCL_Result MicroTCL_ListNext(TCL* tcl, const char** text, MicroTCL_String* element, int* found) {
    const char* p = *text;
    while (MicroTCL_IsSpace(*p) || *p == '\n') {
        p++;
    }
    *found = *p != '\0';
    if (!*found) {
        *text = p;
        return TCL_OK;
    }

    if (*p == '{') {
        int depth = 1;
        const char* start = ++p;
        while (*p != '\0') {
            if (*p == '\\' && p[1] != '\0') {
                p += 2;
                continue;
            }
            if (*p == '{') {
                depth++;
            }
            else if (*p == '}' && --depth == 0) {
                break;
            }
            p++;
        }
        if (*p != '}') {
            return TCL_Error(tcl, "unmatched open brace in list");
        }
        if (!MicroTCL_StringAppend(element, start, (size_t)(p - start))) {
            return MicroTCL_OutOfMemory(tcl);
        }
        p++;
        if (*p != '\0' && !MicroTCL_IsSpace(*p) && *p != '\n') {
            return TCL_Error(tcl, "list element in braces followed by \"%c\" instead of space", *p);
        }
    }
    else if (*p == '"') {
        p++;
        while (*p != '\0' && *p != '"') {
            int appended = (*p == '\\') ? MicroTCL_Backslash(&p, element) : MicroTCL_StringAppendChar(element, *p++);
            if (!appended) {
                return MicroTCL_OutOfMemory(tcl);
            }
        }
        if (*p != '"') {
            return TCL_Error(tcl, "unmatched open quote in list");
        }
        p++;
        if (*p != '\0' && !MicroTCL_IsSpace(*p) && *p != '\n') {
            return TCL_Error(tcl, "list element in quotes followed by \"%c\" instead of space", *p);
        }
    }
    else {
        while (*p != '\0' && !MicroTCL_IsSpace(*p) && *p != '\n') {
            int appended = (*p == '\\') ? MicroTCL_Backslash(&p, element) : MicroTCL_StringAppendChar(element, *p++);
            if (!appended) {
                return MicroTCL_OutOfMemory(tcl);
            }
        }
    }

    // An empty element still needs to be a string.
    if (!MicroTCL_StringReserve(element, 0)) {
        return MicroTCL_OutOfMemory(tcl);
    }
    element->data[element->length] = '\0';
    *text = p;
    return TCL_OK;
}

MICROTCL_API char** TCL_SplitList(TCL* tcl, const char* list, int* count) {
    if (tcl == NULL || list == NULL || count == NULL) {
        return NULL;
    }

    // Count the elements and their lengths, then put them in a single allocation.
    size_t total = 0;
    int elements = 0;
    const char* p = list;
    for (;;) {
        MicroTCL_String element = MicroTCL_StringNew(tcl);
        int found = 0;
        if (MicroTCL_ListNext(tcl, &p, &element, &found) != TCL_OK) {
            MicroTCL_StringFree(&element);
            return NULL;
        }
        if (!found) {
            break;
        }
        total += element.length + 1;
        elements++;
        MicroTCL_StringFree(&element);
    }

    size_t pointers = sizeof(char*) * ((size_t)elements + 1);
    char** items = (char**)MICROTCL_MALLOC(pointers + total);
    if (items == NULL) {
        MicroTCL_OutOfMemory(tcl);
        return NULL;
    }
    char* storage = (char*)items + pointers;
    p = list;
    for (int i = 0; i < elements; i++) {
        MicroTCL_String element = MicroTCL_StringNew(tcl);
        int found = 0;
        if (MicroTCL_ListNext(tcl, &p, &element, &found) != TCL_OK) {
            MicroTCL_StringFree(&element);
            MICROTCL_FREE(items);
            return NULL;
        }
        items[i] = storage;
        MICROTCL_MEMCPY(storage, MicroTCL_StringText(&element), element.length + 1);
        storage += element.length + 1;
        MicroTCL_StringFree(&element);
    }
    items[elements] = NULL;
    *count = elements;
    return items;
}

/*
 * Appends an element to a list, quoting it like Tcl so that it reads back the same: in braces
 * when it has whitespace or other special characters, and with backslashes when braces wouldn't
 * read back, or for a lone ] or ".
 */
static int MicroTCL_ListAppend(MicroTCL_String* list, const char* element) {
    if (list->length > 0 && !MicroTCL_StringAppendChar(list, ' ')) {
        return 0;
    }
    size_t length = MICROTCL_STRLEN(element);
    if (length == 0) {
        return MicroTCL_StringAppend(list, "{}", 2);
    }

    // A # only needs quoting for the first element, where it could read as a comment.
    int brace = (element[0] == '#' && list->length == 0) || element[0] == '"';
    int escape = 0;
    int depth = 0;
    int balanced = 1;
    int backslashNewline = 0;
    for (size_t i = 0; i < length; i++) {
        char c = element[i];
        if (MicroTCL_IsSpace(c) || c == '\n' || c == ';' || c == '$' || c == '[') {
            brace = 1;
        }
        else if (c == '{') {
            brace = 1;
            depth++;
        }
        else if (c == '}') {
            brace = 1;
            if (--depth < 0) {
                balanced = 0;
            }
        }
        else if (c == '\\') {
            // A backslash keeps what follows from counting, like an escaped brace.
            brace = 1;
            backslashNewline |= element[i + 1] == '\n';
            i += (element[i + 1] != '\0') ? 1 : 0;
        }
        else if (c == ']' || c == '"') {
            escape = 1;
        }
    }
    if (!brace && !escape) {
        return MicroTCL_StringAppend(list, element, length);
    }

    // Braces can't end with an odd number of backslashes, which would escape the brace.
    size_t trailing = 0;
    while (trailing < length && element[length - 1 - trailing] == '\\') {
        trailing++;
    }
    if (brace && balanced && depth == 0 && trailing % 2 == 0 && !backslashNewline) {
        return MicroTCL_StringAppendChar(list, '{') && MicroTCL_StringAppend(list, element, length) && MicroTCL_StringAppendChar(list, '}');
    }

    for (size_t i = 0; i < length; i++) {
        char c = element[i];
        int appended;
        switch (c) {
            case '\n': appended = MicroTCL_StringAppend(list, "\\n", 2); break;
            case '\t': appended = MicroTCL_StringAppend(list, "\\t", 2); break;
            case '\r': appended = MicroTCL_StringAppend(list, "\\r", 2); break;
            case '\v': appended = MicroTCL_StringAppend(list, "\\v", 2); break;
            case '\f': appended = MicroTCL_StringAppend(list, "\\f", 2); break;
            case ' ': case ';': case '$': case '[': case ']': case '"': case '\\': case '{': case '}':
                appended = MicroTCL_StringAppendChar(list, '\\') && MicroTCL_StringAppendChar(list, c);
                break;
            case '#':
                appended = (i == 0 && list->length == 0) ? MicroTCL_StringAppend(list, "\\#", 2) : MicroTCL_StringAppendChar(list, c);
                break;
            default: appended = MicroTCL_StringAppendChar(list, c); break;
        }
        if (!appended) {
            return 0;
        }
    }
    return 1;
}

/* TCL_MergeList(), within the interpreter's string limit when there is one. */
static char* MicroTCL_MergeList(TCL* tcl, int count, const char* const* items) {
    MicroTCL_String list = MicroTCL_StringNew(tcl);
    for (int i = 0; i < count; i++) {
        if (!MicroTCL_ListAppend(&list, items[i] != NULL ? items[i] : "")) {
            MicroTCL_StringFree(&list);
            return NULL;
        }
    }
    return MicroTCL_StringTake(&list);
}

MICROTCL_API char* TCL_MergeList(int count, const char* const* items) {
    return MicroTCL_MergeList(NULL, count, items);
}

#ifndef MICROTCL_NO_LISTS
/* Sets the result to a list of the strings. */
static TCL_Result MicroTCL_SetResultList(TCL* tcl, int count, const char* const* items) {
    char* list = MicroTCL_MergeList(tcl, count, items);
    if (list == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    TCL_Result result = TCL_SetResult(tcl, list);
    MICROTCL_FREE(list);
    return result;
}
#endif

#if !defined(MICROTCL_NO_LISTS) || !defined(MICROTCL_NO_STRING)
/* Parses an index into something of the given length, like 2, end or end-1. */
static TCL_Result MicroTCL_GetIndex(TCL* tcl, const char* text, int length, int* index) {
    int offset = 0;
    if (text[0] == 'e' && text[1] == 'n' && text[2] == 'd') {
        if (text[3] != '\0' && ((text[3] != '-' && text[3] != '+') || !MicroTCL_ParseInt(text + 4, &offset))) {
            return TCL_Error(tcl, "bad index \"%s\": must be integer?[+-]integer? or end?[+-]integer?", text);
        }
        // Past the ends of an int is past the ends of anything, so it stops there rather than overflowing.
        if (text[3] == '-') {
            offset = (offset == INT_MIN) ? INT_MAX : -offset;
        }
        int end = length - 1;
        *index = (offset > 0 && end > INT_MAX - offset) ? INT_MAX : (offset < 0 && end < INT_MIN - offset) ? INT_MIN : end + offset;
        return TCL_OK;
    }
    if (!MicroTCL_ParseInt(text, index)) {
        return TCL_Error(tcl, "bad index \"%s\": must be integer?[+-]integer? or end?[+-]integer?", text);
    }
    return TCL_OK;
}
#endif

/* Expressions */

typedef enum MicroTCL_ValueType {
    MICROTCL_VALUE_INT,
    MICROTCL_VALUE_FLOAT,
    MICROTCL_VALUE_STRING
} MicroTCL_ValueType;

typedef struct MicroTCL_Value {
    MicroTCL_ValueType type;
    int i;
    float f;
    char* s;
} MicroTCL_Value;

typedef struct MicroTCL_Expr {
    TCL* tcl;
    const char* text;
    const char* p;
    int evaluate; /* False within the side of && || ?: that isn't taken, which isn't evaluated. */
    TCL_Result code;
} MicroTCL_Expr;

static void MicroTCL_ValueFree(MicroTCL_Value* value) {
    MICROTCL_FREE(value->s);
    value->s = NULL;
}

static void MicroTCL_ValueInt(MicroTCL_Value* value, int i) {
    value->type = MICROTCL_VALUE_INT;
    value->i = i;
    value->s = NULL;
}

#ifndef MICROTCL_NO_FLOAT
static void MicroTCL_ValueFloat(MicroTCL_Value* value, float f) {
    value->type = MICROTCL_VALUE_FLOAT;
    value->f = f;
    value->s = NULL;
}
#endif

/* A value from text, which is a number when it looks like one, like Tcl. */
static int MicroTCL_ValueText(MicroTCL_Value* value, const char* text, size_t length) {
    value->s = MicroTCL_StrDup(text, length);
    if (value->s == NULL) {
        return 0;
    }
    if (MicroTCL_ParseInt(value->s, &value->i)) {
        value->type = MICROTCL_VALUE_INT;
    }
#ifndef MICROTCL_NO_FLOAT
    else if (MicroTCL_ParseFloat(value->s, &value->f)) {
        value->type = MICROTCL_VALUE_FLOAT;
    }
#endif
    else {
        value->type = MICROTCL_VALUE_STRING;
    }
    return 1;
}

/* The value as text, in a buffer for numbers. */
static const char* MicroTCL_ValueString(const MicroTCL_Value* value, char* buffer, size_t size) {
    if (value->s != NULL) {
        return value->s;
    }
#ifndef MICROTCL_NO_FLOAT
    if (value->type == MICROTCL_VALUE_FLOAT) {
        MicroTCL_FormatFloat(value->f, buffer, size);
        return buffer;
    }
#endif
    MicroTCL_Format(buffer, size, "%d", value->i);
    return buffer;
}

static int MicroTCL_ExprFail(MicroTCL_Expr* expr, const char* format, ...) {
    va_list args;
    va_start(args, format);
    MicroTCL_SetResultV(expr->tcl, format, args);
    va_end(args);
    expr->code = TCL_ERROR;
    return 0;
}

static int MicroTCL_ExprSyntax(MicroTCL_Expr* expr) {
    return MicroTCL_ExprFail(expr, "syntax error in expression \"%s\"", expr->text);
}

static void MicroTCL_ExprSpace(MicroTCL_Expr* expr) {
    while (MicroTCL_IsSpace(*expr->p) || *expr->p == '\n') {
        expr->p++;
    }
}

/* Matches an operator, which for words like eq can't be followed by another letter. */
static int MicroTCL_ExprMatch(MicroTCL_Expr* expr, const char* op) {
    MicroTCL_ExprSpace(expr);
    size_t length = MICROTCL_STRLEN(op);
    for (size_t i = 0; i < length; i++) {
        if (expr->p[i] != op[i]) {
            return 0;
        }
    }
    if (MicroTCL_IsAlpha(op[0]) && MicroTCL_IsVarChar(expr->p[length])) {
        return 0;
    }
    expr->p += length;
    return 1;
}

/* Peeks for an operator, without consuming it. */
static int MicroTCL_ExprPeek(MicroTCL_Expr* expr, const char* op) {
    const char* p = expr->p;
    int matched = MicroTCL_ExprMatch(expr, op);
    expr->p = p;
    return matched;
}

static int MicroTCL_ExprBoolean(MicroTCL_Expr* expr, const MicroTCL_Value* value, int* result) {
    if (value->type == MICROTCL_VALUE_INT) {
        *result = value->i != 0;
        return 1;
    }
#ifndef MICROTCL_NO_FLOAT
    if (value->type == MICROTCL_VALUE_FLOAT) {
        *result = value->f != 0.0f;
        return 1;
    }
#endif
    if (MicroTCL_ParseBoolean(value->s, result)) {
        return 1;
    }
    return MicroTCL_ExprFail(expr, "expected boolean value but got \"%s\"", value->s);
}

/* Fails unless the value is a number, for an operator. side is "left operand", "right operand" or "operand". */
static int MicroTCL_ExprNumeric(MicroTCL_Expr* expr, const MicroTCL_Value* value, const char* op, const char* side) {
    if (value->type != MICROTCL_VALUE_STRING) {
        return 1;
    }
    return MicroTCL_ExprFail(expr, "cannot use non-numeric string \"%s\" as %s of \"%s\"", value->s, side, op);
}

/* Fails unless the value is a whole number, for an operator like %. */
static int MicroTCL_ExprInteger(MicroTCL_Expr* expr, const MicroTCL_Value* value, const char* op, const char* side) {
    if (!MicroTCL_ExprNumeric(expr, value, op, side)) {
        return 0;
    }
#ifndef MICROTCL_NO_FLOAT
    if (value->type == MICROTCL_VALUE_FLOAT) {
        char buffer[32];
        return MicroTCL_ExprFail(expr, "cannot use floating-point value \"%s\" as %s of \"%s\"", MicroTCL_ValueString(value, buffer, sizeof(buffer)), side, op);
    }
#endif
    return 1;
}

#ifndef MICROTCL_NO_FLOAT
static float MicroTCL_ValueToFloat(const MicroTCL_Value* value) {
    return (value->type == MICROTCL_VALUE_INT) ? (float)value->i : value->f;
}
#endif

/* Skips a [command substitution] at p, which starts with the [, without evaluating it. */
static const char* MicroTCL_SkipBracket(const char* p) {
    int depth = 0;
    int braces = 0;
    for (; *p != '\0'; p++) {
        if (*p == '\\' && p[1] != '\0') {
            p++;
        }
        else if (*p == '{') {
            braces++;
        }
        else if (*p == '}' && braces > 0) {
            braces--;
        }
        else if (braces == 0 && *p == '[') {
            depth++;
        }
        else if (braces == 0 && *p == ']' && --depth == 0) {
            return p + 1;
        }
    }
    return NULL;
}

static int MicroTCL_ExprTernary(MicroTCL_Expr* expr, MicroTCL_Value* out);

/* Appends a $variable or [command] in an expression, or skips it when not evaluating. */
static int MicroTCL_ExprSubst(MicroTCL_Expr* expr, MicroTCL_String* out) {
    TCL* tcl = expr->tcl;
    if (*expr->p == '[') {
        if (!expr->evaluate) {
            const char* end = MicroTCL_SkipBracket(expr->p);
            if (end == NULL) {
                return MicroTCL_ExprFail(expr, "missing close-bracket");
            }
            expr->p = end;
            return 1;
        }
        TCL_Result result = MicroTCL_SubstCommand(tcl, &expr->p, out);
        if (result != TCL_OK) {
            expr->code = result;
            return 0;
        }
        return 1;
    }

    if (!expr->evaluate) {
        // Skip the name, and any (index).
        expr->p++;
        if (*expr->p == '{') {
            while (*expr->p != '\0' && *expr->p != '}') {
                expr->p++;
            }
            expr->p += (*expr->p == '}') ? 1 : 0;
            return 1;
        }
        while (MicroTCL_IsVarChar(*expr->p) || (expr->p[0] == ':' && expr->p[1] == ':')) {
            expr->p++;
        }
        if (*expr->p == '(') {
            while (*expr->p != '\0' && *expr->p != ')') {
                expr->p++;
            }
            expr->p += (*expr->p == ')') ? 1 : 0;
        }
        return 1;
    }
    TCL_Result result = MicroTCL_SubstVar(tcl, &expr->p, out);
    if (result != TCL_OK) {
        expr->code = result;
        return 0;
    }
    return 1;
}

/* A function, like abs(x), with its arguments already read. */
static int MicroTCL_ExprFunction(MicroTCL_Expr* expr, const char* name, MicroTCL_Value* args, int count, MicroTCL_Value* out) {
    MicroTCL_ValueInt(out, 0);
    if (!expr->evaluate) {
        return 1;
    }
#ifdef MICROTCL_NO_EXPR_FUNCTIONS
    (void)args;
    (void)count;
    return MicroTCL_ExprFail(expr, "invalid command name \"tcl::mathfunc::%s\"", name);
#else
    int one = count == 1;
    if (MicroTCL_StrEqual(name, "bool")) {
        int truth = 0;
        if (!one) {
            return MicroTCL_ExprFail(expr, "%s arguments for math function \"bool\"", (count < 1) ? "not enough" : "too many");
        }
        if (!MicroTCL_ExprBoolean(expr, &args[0], &truth)) {
            return 0;
        }
        MicroTCL_ValueInt(out, truth);
        return 1;
    }
    int known = MicroTCL_StrEqual(name, "abs") || MicroTCL_StrEqual(name, "int") ||
        MicroTCL_StrEqual(name, "round") || MicroTCL_StrEqual(name, "min") || MicroTCL_StrEqual(name, "max");
#ifndef MICROTCL_NO_FLOAT
    known = known || MicroTCL_StrEqual(name, "double");
#endif
    if (!known) {
        return MicroTCL_ExprFail(expr, "invalid command name \"tcl::mathfunc::%s\"", name);
    }
    int minimum = 1;
    int maximum = (name[0] == 'm') ? 8 : 1;
    if (count < minimum || count > maximum) {
        return MicroTCL_ExprFail(expr, "%s arguments for math function \"%s\"", (count < minimum) ? "not enough" : "too many", name);
    }
    for (int i = 0; i < count; i++) {
        if (args[i].type == MICROTCL_VALUE_STRING) {
            return MicroTCL_ExprFail(expr, "expected number but got \"%s\"", args[i].s);
        }
    }
    if (MicroTCL_StrEqual(name, "abs") && one) {
        if (args[0].type == MICROTCL_VALUE_INT) {
            MicroTCL_ValueInt(out, (args[0].i < 0) ? (int)(0U - (unsigned int)args[0].i) : args[0].i);
        }
#ifndef MICROTCL_NO_FLOAT
        else {
            MicroTCL_ValueFloat(out, (args[0].f < 0) ? -args[0].f : args[0].f);
        }
#endif
        return 1;
    }
#ifndef MICROTCL_NO_FLOAT
    if (MicroTCL_StrEqual(name, "double") && one) {
        MicroTCL_ValueFloat(out, MicroTCL_ValueToFloat(&args[0]));
        return 1;
    }
#endif
    if ((MicroTCL_StrEqual(name, "int") || MicroTCL_StrEqual(name, "round")) && one) {
        if (args[0].type == MICROTCL_VALUE_INT) {
            MicroTCL_ValueInt(out, args[0].i);
            return 1;
        }
#ifndef MICROTCL_NO_FLOAT
        float f = args[0].f;
        if (name[0] == 'r') {
            // Halves round away from zero.
            f = (f < 0) ? f - 0.5f : f + 0.5f;
        }
        // INT_MIN is a power of two, so it's exact as a float, unlike INT_MAX.
        if (!(f >= (float)INT_MIN && f < -(float)INT_MIN)) {
            return MicroTCL_ExprFail(expr, "integer value too large to represent");
        }
        MicroTCL_ValueInt(out, (int)f);
#endif
        return 1;
    }
    if ((MicroTCL_StrEqual(name, "min") || MicroTCL_StrEqual(name, "max")) && count > 0) {
        int maximum = name[1] == 'a';
        int best = 0;
        for (int i = 1; i < count; i++) {
#ifndef MICROTCL_NO_FLOAT
            float a = MicroTCL_ValueToFloat(&args[i]);
            float b = MicroTCL_ValueToFloat(&args[best]);
#else
            int a = args[i].i;
            int b = args[best].i;
#endif
            if (maximum ? a > b : a < b) {
                best = i;
            }
        }
        *out = args[best];
        out->s = NULL;
        return 1;
    }
    return MicroTCL_ExprSyntax(expr);
#endif
}

static int MicroTCL_ExprPrimary(MicroTCL_Expr* expr, MicroTCL_Value* out) {
    MicroTCL_ExprSpace(expr);
    const char* p = expr->p;
    MicroTCL_ValueInt(out, 0);

    // (Parentheses)
    if (*p == '(') {
        expr->p++;
        if (!MicroTCL_ExprTernary(expr, out)) {
            return 0;
        }
        if (!MicroTCL_ExprMatch(expr, ")")) {
            MicroTCL_ValueFree(out);
            if (*expr->p == '\0') {
                return MicroTCL_ExprFail(expr, "unbalanced open paren\nin expression \"%s\"", expr->text);
            }
            return MicroTCL_ExprSyntax(expr);
        }
        return 1;
    }

    // Numbers
    if (MicroTCL_IsDigit(*p) || (*p == '.' && MicroTCL_IsDigit(p[1]))) {
        const char* start = p;
        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X' || p[1] == 'o' || p[1] == 'O' || p[1] == 'b' || p[1] == 'B')) {
            p += 2;
            while (MicroTCL_HexValue(*p) >= 0) {
                p++;
            }
        }
        else {
            while (MicroTCL_IsDigit(*p)) {
                p++;
            }
            if (*p == '.') {
                p++;
                while (MicroTCL_IsDigit(*p)) {
                    p++;
                }
            }
            if ((*p == 'e' || *p == 'E') && (MicroTCL_IsDigit(p[1]) || ((p[1] == '+' || p[1] == '-') && MicroTCL_IsDigit(p[2])))) {
                p += 2;
                while (MicroTCL_IsDigit(*p)) {
                    p++;
                }
            }
        }
        if (!MicroTCL_ValueText(out, start, (size_t)(p - start))) {
            expr->code = MicroTCL_OutOfMemory(expr->tcl);
            return 0;
        }
        if (out->type == MICROTCL_VALUE_STRING) {
            MicroTCL_ValueFree(out);
            return MicroTCL_ExprFail(expr, "invalid number in expression \"%s\"", expr->text);
        }
        MicroTCL_ValueFree(out);
        expr->p = p;
        return 1;
    }

    // $variables, [commands], "strings" and {strings}
    if (*p == '$' || *p == '[' || *p == '"' || *p == '{') {
        MicroTCL_String text = MicroTCL_StringNew(expr->tcl);
        int ok = 1;
        if (*p == '{') {
            int depth = 1;
            const char* start = ++p;
            while (*p != '\0' && depth > 0) {
                if (*p == '\\' && p[1] != '\0') {
                    p++;
                }
                else if (*p == '{') {
                    depth++;
                }
                else if (*p == '}') {
                    depth--;
                }
                p++;
            }
            if (depth != 0) {
                return MicroTCL_ExprFail(expr, "missing close-brace");
            }
            ok = MicroTCL_StringAppend(&text, start, (size_t)(p - start - 1));
            expr->p = p;
        }
        else if (*p == '"') {
            expr->p++;
            while (ok && *expr->p != '\0' && *expr->p != '"') {
                if (*expr->p == '$' || *expr->p == '[') {
                    ok = MicroTCL_ExprSubst(expr, &text);
                    if (!ok) {
                        MicroTCL_StringFree(&text);
                        return 0;
                    }
                }
                else if (*expr->p == '\\') {
                    ok = MicroTCL_Backslash(&expr->p, &text);
                }
                else {
                    ok = MicroTCL_StringAppendChar(&text, *expr->p++);
                }
            }
            if (*expr->p != '"') {
                MicroTCL_StringFree(&text);
                return MicroTCL_ExprFail(expr, "missing \"");
            }
            expr->p++;
        }
        else if (!MicroTCL_ExprSubst(expr, &text)) {
            MicroTCL_StringFree(&text);
            return 0;
        }
        if (!ok || !MicroTCL_ValueText(out, MicroTCL_StringText(&text), text.length)) {
            MicroTCL_StringFree(&text);
            expr->code = MicroTCL_OutOfMemory(expr->tcl);
            return 0;
        }
        MicroTCL_StringFree(&text);
        return 1;
    }

    // Functions, like abs(x), and booleans, like true.
    if (MicroTCL_IsAlpha(*p)) {
        const char* start = p;
        while (MicroTCL_IsVarChar(*p)) {
            p++;
        }
        char name[16];
        size_t length = (size_t)(p - start);
        if (length >= sizeof(name)) {
            return MicroTCL_ExprFail(expr, "invalid bareword \"%.*s\"", (int)length, start);
        }
        MICROTCL_MEMCPY(name, start, length);
        name[length] = '\0';
        expr->p = p;

        MicroTCL_ExprSpace(expr);
        if (*expr->p != '(') {
            int truth;
            if (MicroTCL_ParseBoolean(name, &truth)) {
                MicroTCL_ValueInt(out, truth);
                return 1;
            }
            return MicroTCL_ExprFail(expr, "invalid bareword \"%s\"\nin expression \"%s\";\nshould be \"$%s\" or \"{%s}\" or \"%s(...)\" or ...", name, expr->text, name, name, name);
        }
        expr->p++;
        MicroTCL_Value args[8];
        int count = 0;
        MicroTCL_ExprSpace(expr);
        if (*expr->p != ')') {
            for (;;) {
                if (count >= 8) {
                    for (int i = 0; i < count; i++) {
                        MicroTCL_ValueFree(&args[i]);
                    }
                    return MicroTCL_ExprFail(expr, "too many arguments for math function \"%s\"", name);
                }
                if (!MicroTCL_ExprTernary(expr, &args[count])) {
                    for (int i = 0; i < count; i++) {
                        MicroTCL_ValueFree(&args[i]);
                    }
                    return 0;
                }
                count++;
                if (!MicroTCL_ExprMatch(expr, ",")) {
                    break;
                }
            }
        }
        int ok = MicroTCL_ExprMatch(expr, ")") ? MicroTCL_ExprFunction(expr, name, args, count, out) : MicroTCL_ExprSyntax(expr);
        for (int i = 0; i < count; i++) {
            MicroTCL_ValueFree(&args[i]);
        }
        return ok;
    }

    return MicroTCL_ExprSyntax(expr);
}

static int MicroTCL_ExprUnary(MicroTCL_Expr* expr, MicroTCL_Value* out);

/* ** is right associative, and unary operators bind tighter than it, so -2**2 is 4, like Tcl. */
static int MicroTCL_ExprPower(MicroTCL_Expr* expr, MicroTCL_Value* out) {
    if (!MicroTCL_ExprUnary(expr, out)) {
        return 0;
    }
    if (!MicroTCL_ExprMatch(expr, "**")) {
        return 1;
    }
    MicroTCL_Value exponent;
    if (!MicroTCL_ExprPower(expr, &exponent)) {
        MicroTCL_ValueFree(out);
        return 0;
    }
    MicroTCL_Value base = *out;
    int ok = 1;
    MicroTCL_ValueInt(out, 0);
    if (expr->evaluate) {
        ok = MicroTCL_ExprNumeric(expr, &base, "**", "left operand") && MicroTCL_ExprNumeric(expr, &exponent, "**", "right operand");
        if (ok && base.type == MICROTCL_VALUE_INT && exponent.type == MICROTCL_VALUE_INT) {
            int e = exponent.i;
            if (e < 0) {
                if (base.i == 0) {
                    ok = MicroTCL_ExprFail(expr, "exponentiation of zero by negative power");
                }
                else {
                    MicroTCL_ValueInt(out, (base.i == 1) ? 1 : (base.i == -1) ? ((e % 2 == 0) ? 1 : -1) : 0);
                }
            }
            else {
                unsigned int result = 1;
                unsigned int b = (unsigned int)base.i;
                while (e > 0) {
                    if (e & 1) {
                        result *= b;
                    }
                    b *= b;
                    e >>= 1;
                }
                MicroTCL_ValueInt(out, (int)result);
            }
        }
#ifndef MICROTCL_NO_FLOAT
        else if (ok) {
            float e = MicroTCL_ValueToFloat(&exponent);
            if (!(e >= (float)INT_MIN && e < -(float)INT_MIN) || e != (float)(int)e) {
                ok = MicroTCL_ExprFail(expr, "MicroTCL only supports whole exponents for \"**\"");
            }
            else {
                float b = MicroTCL_ValueToFloat(&base);
                float result = 1.0f;
                int whole = (int)e;
                unsigned int n = (whole < 0) ? 0U - (unsigned int)whole : (unsigned int)whole;
                if (whole < 0) {
                    b = 1.0f / b;
                }
                while (n > 0) {
                    if (n & 1) {
                        result *= b;
                    }
                    b *= b;
                    n >>= 1;
                }
                MicroTCL_ValueFloat(out, result);
            }
        }
#endif
    }
    MicroTCL_ValueFree(&base);
    MicroTCL_ValueFree(&exponent);
    return ok;
}

static int MicroTCL_ExprUnary(MicroTCL_Expr* expr, MicroTCL_Value* out) {
    MicroTCL_ExprSpace(expr);
    char op = *expr->p;
    if (op != '-' && op != '+' && op != '!' && op != '~') {
        return MicroTCL_ExprPrimary(expr, out);
    }
    expr->p++;
    MicroTCL_Value value;
    if (!MicroTCL_ExprUnary(expr, &value)) {
        return 0;
    }
    int ok = 1;
    MicroTCL_ValueInt(out, 0);
    if (expr->evaluate) {
        char name[2] = {op, '\0'};
        if (op == '!') {
            int truth = 0;
            if (value.type == MICROTCL_VALUE_STRING && !MicroTCL_ParseBoolean(value.s, &truth)) {
                ok = MicroTCL_ExprNumeric(expr, &value, name, "operand");
            }
            else {
                ok = MicroTCL_ExprBoolean(expr, &value, &truth);
            }
            MicroTCL_ValueInt(out, !truth);
        }
        else if (op == '~') {
            ok = MicroTCL_ExprInteger(expr, &value, name, "operand");
            MicroTCL_ValueInt(out, ~value.i);
        }
        else if ((ok = MicroTCL_ExprNumeric(expr, &value, name, "operand")) != 0) {
            if (value.type == MICROTCL_VALUE_INT) {
                MicroTCL_ValueInt(out, (op == '-') ? (int)(0U - (unsigned int)value.i) : value.i);
            }
#ifndef MICROTCL_NO_FLOAT
            else {
                MicroTCL_ValueFloat(out, (op == '-') ? -value.f : value.f);
            }
#endif
        }
    }
    MicroTCL_ValueFree(&value);
    return ok;
}

/* Applies a binary operator to two numbers or strings. */
static int MicroTCL_ExprBinary(MicroTCL_Expr* expr, const char* op, MicroTCL_Value* a, MicroTCL_Value* b, MicroTCL_Value* out) {
    MicroTCL_ValueInt(out, 0);
    if (!expr->evaluate) {
        return 1;
    }
    char bufferA[32];
    char bufferB[32];

    // String comparisons
    if (MicroTCL_StrEqual(op, "eq") || MicroTCL_StrEqual(op, "ne")) {
        int equal = MicroTCL_StrEqual(MicroTCL_ValueString(a, bufferA, sizeof(bufferA)), MicroTCL_ValueString(b, bufferB, sizeof(bufferB)));
        MicroTCL_ValueInt(out, (op[0] == 'e') ? equal : !equal);
        return 1;
    }
    if (MicroTCL_StrEqual(op, "in") || MicroTCL_StrEqual(op, "ni")) {
        int count = 0;
        char** items = TCL_SplitList(expr->tcl, MicroTCL_ValueString(b, bufferB, sizeof(bufferB)), &count);
        if (items == NULL) {
            expr->code = TCL_ERROR;
            return 0;
        }
        const char* needle = MicroTCL_ValueString(a, bufferA, sizeof(bufferA));
        int found = 0;
        for (int i = 0; i < count && !found; i++) {
            found = MicroTCL_StrEqual(items[i], needle);
        }
        MICROTCL_FREE(items);
        MicroTCL_ValueInt(out, (op[0] == 'i') ? found : !found);
        return 1;
    }

    // Comparisons are numeric when both sides are numbers, and otherwise compare the strings.
    int compare = MicroTCL_StrEqual(op, "==") || MicroTCL_StrEqual(op, "!=") || op[0] == '<' || op[0] == '>';
    if (compare && !MicroTCL_StrEqual(op, "<<") && !MicroTCL_StrEqual(op, ">>")) {
        int order;
        if (a->type != MICROTCL_VALUE_STRING && b->type != MICROTCL_VALUE_STRING) {
            order = (a->i < b->i) ? -1 : (a->i > b->i) ? 1 : 0;
#ifndef MICROTCL_NO_FLOAT
            if (a->type != MICROTCL_VALUE_INT || b->type != MICROTCL_VALUE_INT) {
                float x = MicroTCL_ValueToFloat(a);
                float y = MicroTCL_ValueToFloat(b);
                order = (x < y) ? -1 : (x > y) ? 1 : 0;
            }
#endif
        }
        else {
            order = MicroTCL_StrCompare(MicroTCL_ValueString(a, bufferA, sizeof(bufferA)), MicroTCL_ValueString(b, bufferB, sizeof(bufferB)));
        }
        int result;
        if (op[0] == '=') result = order == 0;
        else if (op[0] == '!') result = order != 0;
        else if (MicroTCL_StrEqual(op, "<")) result = order < 0;
        else if (MicroTCL_StrEqual(op, ">")) result = order > 0;
        else if (MicroTCL_StrEqual(op, "<=")) result = order <= 0;
        else result = order >= 0;
        MicroTCL_ValueInt(out, result);
        return 1;
    }

    // Whole numbers only
    int integerOnly = MicroTCL_StrEqual(op, "%") || MicroTCL_StrEqual(op, "&") || MicroTCL_StrEqual(op, "|") ||
        MicroTCL_StrEqual(op, "^") || MicroTCL_StrEqual(op, "<<") || MicroTCL_StrEqual(op, ">>");
    if (integerOnly) {
        if (!MicroTCL_ExprInteger(expr, a, op, "left operand") || !MicroTCL_ExprInteger(expr, b, op, "right operand")) {
            return 0;
        }
        int x = a->i;
        int y = b->i;
        int result = 0;
        switch (op[0]) {
            case '%':
                if (y == 0) {
                    return MicroTCL_ExprFail(expr, "divide by zero");
                }
                // The remainder has the sign of the divisor, like Tcl.
                result = (y == -1) ? 0 : x % y;
                if (result != 0 && ((result < 0) != (y < 0))) {
                    result += y;
                }
                break;
            case '&': result = x & y; break;
            case '|': result = x | y; break;
            case '^': result = x ^ y; break;
            default:
                if (y < 0) {
                    return MicroTCL_ExprFail(expr, "negative shift argument");
                }
                if (op[0] == '<') {
                    result = (y >= (int)(sizeof(int) * CHAR_BIT)) ? 0 : (int)((unsigned int)x << y);
                }
                else {
                    result = (y >= (int)(sizeof(int) * CHAR_BIT)) ? ((x < 0) ? -1 : 0) : ((x < 0) ? ~(int)((unsigned int)~x >> y) : (int)((unsigned int)x >> y));
                }
                break;
        }
        MicroTCL_ValueInt(out, result);
        return 1;
    }

    // Arithmetic, with whole numbers wrapping around past the ends of an int.
    if (!MicroTCL_ExprNumeric(expr, a, op, "left operand") || !MicroTCL_ExprNumeric(expr, b, op, "right operand")) {
        return 0;
    }
    if (a->type == MICROTCL_VALUE_INT && b->type == MICROTCL_VALUE_INT) {
        unsigned int x = (unsigned int)a->i;
        unsigned int y = (unsigned int)b->i;
        switch (op[0]) {
            case '+': MicroTCL_ValueInt(out, (int)(x + y)); return 1;
            case '-': MicroTCL_ValueInt(out, (int)(x - y)); return 1;
            case '*': MicroTCL_ValueInt(out, (int)(x * y)); return 1;
            default: {
                int dividend = a->i;
                int divisor = b->i;
                if (divisor == 0) {
                    return MicroTCL_ExprFail(expr, "divide by zero");
                }
                if (divisor == -1) {
                    MicroTCL_ValueInt(out, (int)(0U - x));
                    return 1;
                }
                // Rounded down, like Tcl, rather than towards zero.
                int quotient = dividend / divisor;
                if (dividend % divisor != 0 && ((dividend < 0) != (divisor < 0))) {
                    quotient--;
                }
                MicroTCL_ValueInt(out, quotient);
                return 1;
            }
        }
    }
#ifndef MICROTCL_NO_FLOAT
    float x = MicroTCL_ValueToFloat(a);
    float y = MicroTCL_ValueToFloat(b);
    switch (op[0]) {
        case '+': MicroTCL_ValueFloat(out, x + y); break;
        case '-': MicroTCL_ValueFloat(out, x - y); break;
        case '*': MicroTCL_ValueFloat(out, x * y); break;
        default:
            if (y == 0.0f) {
                // Infinity, signed by both sides, like Tcl, and an error for 0.0 / 0.0.
                if (x == 0.0f || x != x) {
                    return MicroTCL_ExprFail(expr, "domain error: argument not in valid range");
                }
                // -0.0 differs from 0.0 only by the sign bit, which is the bit 1.0 and -1.0 differ by.
                float one = 1.0f;
                float minusOne = -1.0f;
                unsigned char zeroBytes[sizeof(float)];
                unsigned char oneBytes[sizeof(float)];
                unsigned char minusBytes[sizeof(float)];
                MICROTCL_MEMCPY(zeroBytes, &y, sizeof(float));
                MICROTCL_MEMCPY(oneBytes, &one, sizeof(float));
                MICROTCL_MEMCPY(minusBytes, &minusOne, sizeof(float));
                int negativeZero = 0;
                for (size_t i = 0; i < sizeof(float); i++) {
                    negativeZero |= (zeroBytes[i] & (oneBytes[i] ^ minusBytes[i])) != 0;
                }
                float infinity = 3.40282347e38f;
                infinity *= 2.0f;
                MicroTCL_ValueFloat(out, ((x < 0) != negativeZero) ? -infinity : infinity);
                break;
            }
            MicroTCL_ValueFloat(out, x / y);
            break;
    }
#endif
    return 1;
}

/* A level of binary operators, from the tightest binding to the loosest. */
static const char* const MicroTCL_ExprLevels[][5] = {
    {"*", "/", "%", NULL, NULL},
    {"+", "-", NULL, NULL, NULL},
    {"<<", ">>", NULL, NULL, NULL},
    {"<=", ">=", "<", ">", NULL},
    {"==", "!=", NULL, NULL, NULL},
    {"eq", "ne", NULL, NULL, NULL},
    {"in", "ni", NULL, NULL, NULL},
    {"&", NULL, NULL, NULL, NULL},
    {"^", NULL, NULL, NULL, NULL},
    {"|", NULL, NULL, NULL, NULL},
};

static int MicroTCL_ExprLevel(MicroTCL_Expr* expr, int level, MicroTCL_Value* out) {
    if (level < 0) {
        return MicroTCL_ExprPower(expr, out);
    }
    if (!MicroTCL_ExprLevel(expr, level - 1, out)) {
        return 0;
    }
    for (;;) {
        const char* op = NULL;
        for (int i = 0; i < 5 && MicroTCL_ExprLevels[level][i] != NULL; i++) {
            const char* candidate = MicroTCL_ExprLevels[level][i];
            // Don't take the first character of a longer operator, like & of &&, or * of **.
            if ((MicroTCL_StrEqual(candidate, "&") && MicroTCL_ExprPeek(expr, "&&")) ||
                (MicroTCL_StrEqual(candidate, "|") && MicroTCL_ExprPeek(expr, "||")) ||
                (MicroTCL_StrEqual(candidate, "*") && MicroTCL_ExprPeek(expr, "**")) ||
                (MicroTCL_StrEqual(candidate, "<") && MicroTCL_ExprPeek(expr, "<<")) ||
                (MicroTCL_StrEqual(candidate, ">") && MicroTCL_ExprPeek(expr, ">>"))) {
                continue;
            }
            if (MicroTCL_ExprMatch(expr, candidate)) {
                op = candidate;
                break;
            }
        }
        if (op == NULL) {
            return 1;
        }
        MicroTCL_Value right;
        if (!MicroTCL_ExprLevel(expr, level - 1, &right)) {
            MicroTCL_ValueFree(out);
            return 0;
        }
        MicroTCL_Value left = *out;
        int ok = MicroTCL_ExprBinary(expr, op, &left, &right, out);
        MicroTCL_ValueFree(&left);
        MicroTCL_ValueFree(&right);
        if (!ok) {
            return 0;
        }
    }
}

/* && and ||, which only evaluate their right side when they need to. */
static int MicroTCL_ExprLogical(MicroTCL_Expr* expr, int isOr, MicroTCL_Value* out) {
    int levels = (int)(sizeof(MicroTCL_ExprLevels) / sizeof(MicroTCL_ExprLevels[0]));
    if (!(isOr ? MicroTCL_ExprLogical(expr, 0, out) : MicroTCL_ExprLevel(expr, levels - 1, out))) {
        return 0;
    }
    while (MicroTCL_ExprMatch(expr, isOr ? "||" : "&&")) {
        int truth = 0;
        if (expr->evaluate && !MicroTCL_ExprBoolean(expr, out, &truth)) {
            MicroTCL_ValueFree(out);
            return 0;
        }
        MicroTCL_ValueFree(out);

        int evaluate = expr->evaluate;
        int decided = isOr ? truth : !truth;
        expr->evaluate = evaluate && !decided;
        MicroTCL_Value right;
        int ok = isOr ? MicroTCL_ExprLogical(expr, 0, &right) : MicroTCL_ExprLevel(expr, levels - 1, &right);
        expr->evaluate = evaluate;
        if (!ok) {
            return 0;
        }
        int rightTruth = 0;
        if (expr->evaluate && !decided && !MicroTCL_ExprBoolean(expr, &right, &rightTruth)) {
            MicroTCL_ValueFree(&right);
            return 0;
        }
        MicroTCL_ValueFree(&right);
        MicroTCL_ValueInt(out, decided ? isOr : rightTruth);
    }
    return 1;
}

static int MicroTCL_ExprTernary(MicroTCL_Expr* expr, MicroTCL_Value* out) {
    if (!MicroTCL_ExprLogical(expr, 1, out)) {
        return 0;
    }
    if (!MicroTCL_ExprMatch(expr, "?")) {
        return 1;
    }
    int truth = 0;
    if (expr->evaluate && !MicroTCL_ExprBoolean(expr, out, &truth)) {
        MicroTCL_ValueFree(out);
        return 0;
    }
    MicroTCL_ValueFree(out);

    int evaluate = expr->evaluate;
    MicroTCL_Value yes;
    MicroTCL_Value no;
    expr->evaluate = evaluate && truth;
    if (!MicroTCL_ExprTernary(expr, &yes)) {
        expr->evaluate = evaluate;
        return 0;
    }
    if (!MicroTCL_ExprMatch(expr, ":")) {
        expr->evaluate = evaluate;
        MicroTCL_ValueFree(&yes);
        return MicroTCL_ExprSyntax(expr);
    }
    expr->evaluate = evaluate && !truth;
    if (!MicroTCL_ExprTernary(expr, &no)) {
        expr->evaluate = evaluate;
        MicroTCL_ValueFree(&yes);
        return 0;
    }
    expr->evaluate = evaluate;
    if (truth) {
        *out = yes;
        MicroTCL_ValueFree(&no);
    }
    else {
        *out = no;
        MicroTCL_ValueFree(&yes);
    }
    return 1;
}

static TCL_Result MicroTCL_EvalExpr(TCL* tcl, const char* expression);

MICROTCL_API TCL_Result TCL_EvalExpr(TCL* tcl, const char* expression) {
    if (tcl == NULL || expression == NULL) {
        return TCL_ERROR;
    }

    // [Commands] in the expression aren't part of the script being parsed, for its error line.
    const char* outerText = tcl->text;
    if (tcl->depth == 0) {
        tcl->commandCount = 0;
    }
    tcl->text = expression;
    TCL_Result result = MicroTCL_EvalExpr(tcl, expression);
    tcl->text = outerText;
    return result;
}

static TCL_Result MicroTCL_EvalExpr(TCL* tcl, const char* expression) {
    MicroTCL_Expr expr;
    expr.tcl = tcl;
    expr.text = expression;
    expr.p = expression;
    expr.evaluate = 1;
    expr.code = TCL_OK;

    MicroTCL_Value value;
    MicroTCL_ExprSpace(&expr);
    if (*expr.p == '\0') {
        return TCL_Error(tcl, "empty expression\nin expression \"%s\"", expression);
    }
    if (!MicroTCL_ExprTernary(&expr, &value)) {
        return (expr.code != TCL_OK) ? expr.code : TCL_ERROR;
    }
    MicroTCL_ExprSpace(&expr);
    if (*expr.p != '\0') {
        MicroTCL_ValueFree(&value);
        MicroTCL_ExprSyntax(&expr);
        return TCL_ERROR;
    }
    char buffer[32];
    TCL_Result result = TCL_SetResult(tcl, MicroTCL_ValueString(&value, buffer, sizeof(buffer)));
    MicroTCL_ValueFree(&value);
    return result;
}

/* Evaluates an expression as a condition, for if, while and for. */
static TCL_Result MicroTCL_Condition(TCL* tcl, const char* expression, int* truth) {
    TCL_Result result = TCL_EvalExpr(tcl, expression);
    if (result != TCL_OK) {
        return result;
    }
    return TCL_ParseBoolean(tcl, MicroTCL_StringText(&tcl->result), truth);
}

/* Procedures */

static void MicroTCL_ReleaseProc(void* userdata) {
    MicroTCL_Proc* proc = (MicroTCL_Proc*)userdata;
    if (--proc->references == 0) {
        MICROTCL_FREE(proc->name);
        MICROTCL_FREE(proc->args);
        MICROTCL_FREE(proc->body);
        MICROTCL_FREE(proc);
    }
}

/* The usage of a procedure, for the error when it's called with the wrong arguments. */
static TCL_Result MicroTCL_ProcUsage(TCL* tcl, MicroTCL_Proc* proc, char** params, int count) {
    MicroTCL_String usage = MicroTCL_StringNew(tcl);
    int ok = MicroTCL_StringAppendText(&usage, proc->name);
    for (int i = 0; i < count && ok; i++) {
        int defaults = 0;
        char** param = TCL_SplitList(tcl, params[i], &defaults);
        if (param == NULL || defaults == 0) {
            MICROTCL_FREE(param);
            continue;
        }
        if (i == count - 1 && defaults == 1 && MicroTCL_StrEqual(param[0], "args")) {
            ok = MicroTCL_StringAppendText(&usage, " ?arg ...?");
        }
        else if (defaults > 1) {
            ok = MicroTCL_StringAppendText(&usage, " ?") && MicroTCL_StringAppendText(&usage, param[0]) && MicroTCL_StringAppendChar(&usage, '?');
        }
        else {
            ok = MicroTCL_StringAppendChar(&usage, ' ') && MicroTCL_StringAppendText(&usage, param[0]);
        }
        MICROTCL_FREE(param);
    }
    TCL_Result result = ok ? TCL_WrongArgs(tcl, MicroTCL_StringText(&usage)) : MicroTCL_OutOfMemory(tcl);
    MicroTCL_StringFree(&usage);
    return result;
}

static TCL_Result MicroTCL_CallProc(TCL* tcl, int argc, const char* argv[], void* userdata) {
    MicroTCL_Proc* proc = (MicroTCL_Proc*)userdata;
    int count = 0;
    char** params = TCL_SplitList(tcl, proc->args, &count);
    if (params == NULL) {
        return TCL_ERROR;
    }

    // Its own variables, until it returns.
    proc->references++;
    MicroTCL_Frame frame;
    frame.vars = NULL;
    frame.parent = tcl->frame;
    tcl->frame = &frame;

    TCL_Result result = TCL_OK;
    int used = 1;
    for (int i = 0; i < count && result == TCL_OK; i++) {
        int parts = 0;
        char** param = TCL_SplitList(tcl, params[i], &parts);
        if (param == NULL) {
            result = TCL_ERROR;
            break;
        }
        if (i == count - 1 && parts == 1 && MicroTCL_StrEqual(param[0], "args")) {
            char* rest = MicroTCL_MergeList(tcl, argc - used, argv + used);
            result = (rest != NULL) ? TCL_SetVar(tcl, "args", rest) : MicroTCL_OutOfMemory(tcl);
            MICROTCL_FREE(rest);
            used = argc;
        }
        else if (used < argc) {
            result = TCL_SetVar(tcl, param[0], argv[used++]);
        }
        else if (parts > 1) {
            result = TCL_SetVar(tcl, param[0], param[1]);
        }
        else {
            tcl->frame = frame.parent;
            result = MicroTCL_ProcUsage(tcl, proc, params, count);
            tcl->frame = &frame;
        }
        MICROTCL_FREE(param);
    }
    if (result == TCL_OK && used < argc) {
        tcl->frame = frame.parent;
        result = MicroTCL_ProcUsage(tcl, proc, params, count);
        tcl->frame = &frame;
    }
    MICROTCL_FREE(params);

    if (result == TCL_OK) {
        result = MicroTCL_EvalScript(tcl, proc->body, 0, NULL);
        if (result == TCL_RETURN) {
            result = TCL_OK;
        }
        else if (result == TCL_BREAK || result == TCL_CONTINUE) {
            result = TCL_Error(tcl, "invoked \"%s\" outside of a loop", (result == TCL_BREAK) ? "break" : "continue");
        }
    }

    tcl->frame = frame.parent;
    MicroTCL_FreeVars(&frame);
    MicroTCL_ReleaseProc(proc);
    return result;
}

/* Commands: Variables */

static TCL_Result MicroTCL_CmdSet(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc == 2) {
        const char* value = TCL_GetVar(tcl, argv[1]);
        if (value == NULL) {
            return TCL_Error(tcl, "can't read \"%s\": no such variable", argv[1]);
        }
        return TCL_SetResult(tcl, value);
    }
    if (argc != 3) {
        return TCL_WrongArgs(tcl, "set varName ?newValue?");
    }
    if (TCL_SetVar(tcl, argv[1], argv[2]) != TCL_OK) {
        return TCL_ERROR;
    }
    return TCL_SetResult(tcl, argv[2]);
}

static TCL_Result MicroTCL_CmdUnset(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    int i = 1;
    int complain = 1;
    if (argc > 1 && MicroTCL_StrEqual(argv[1], "-nocomplain")) {
        complain = 0;
        i++;
    }
    for (; i < argc; i++) {
        if (!TCL_UnsetVar(tcl, argv[i]) && complain) {
            return TCL_Error(tcl, "can't unset \"%s\": no such variable", argv[i]);
        }
    }
    return TCL_OK;
}

static TCL_Result MicroTCL_CmdIncr(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2 && argc != 3) {
        return TCL_WrongArgs(tcl, "incr varName ?increment?");
    }
    int value = 0;
    int increment = 1;
    const char* current = TCL_GetVar(tcl, argv[1]);
    if ((current != NULL && TCL_ParseInt(tcl, current, &value) != TCL_OK) || (argc == 3 && TCL_ParseInt(tcl, argv[2], &increment) != TCL_OK)) {
        return TCL_ERROR;
    }
    value = (int)((unsigned int)value + (unsigned int)increment);
    char buffer[32];
    MicroTCL_Format(buffer, sizeof(buffer), "%d", value);
    if (TCL_SetVar(tcl, argv[1], buffer) != TCL_OK) {
        return TCL_ERROR;
    }
    return TCL_SetResult(tcl, buffer);
}

static TCL_Result MicroTCL_CmdAppend(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "append varName ?value ...?");
    }
    MicroTCL_String value = MicroTCL_StringNew(tcl);
    const char* current = TCL_GetVar(tcl, argv[1]);
    int ok = MicroTCL_StringAppendText(&value, current != NULL ? current : "");
    for (int i = 2; i < argc && ok; i++) {
        ok = MicroTCL_StringAppendText(&value, argv[i]);
    }
    TCL_Result result = ok ? TCL_SetVar(tcl, argv[1], MicroTCL_StringText(&value)) : MicroTCL_OutOfMemory(tcl);
    if (result == TCL_OK) {
        result = TCL_SetResult(tcl, MicroTCL_StringText(&value));
    }
    MicroTCL_StringFree(&value);
    return result;
}

static TCL_Result MicroTCL_CmdGlobal(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (tcl->frame == &tcl->global) {
        return TCL_OK;
    }
    for (int i = 1; i < argc; i++) {
        MicroTCL_Var* local = MicroTCL_FindVar(tcl->frame, argv[i]);
        if (local != NULL) {
            if (local->link != NULL) {
                continue;
            }
            return TCL_Error(tcl, "variable \"%s\" already exists", argv[i]);
        }

        // Link a local variable to the global one, creating it unset when it doesn't exist yet.
        MicroTCL_Frame* frame = tcl->frame;
        tcl->frame = &tcl->global;
        MicroTCL_Var* global = MicroTCL_LookupVar(tcl, argv[i], 1);
        tcl->frame = frame;
        local = (global != NULL) ? MicroTCL_LookupVar(tcl, argv[i], 1) : NULL;
        if (local == NULL) {
            return MicroTCL_OutOfMemory(tcl);
        }
        local->link = global;
    }
    return TCL_OK;
}

static TCL_Result MicroTCL_CmdInfo(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc == 3 && MicroTCL_StrEqual(argv[1], "exists")) {
        return TCL_SetResultInt(tcl, TCL_GetVar(tcl, argv[2]) != NULL);
    }
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "info subcommand ?arg ...?");
    }
    if (MicroTCL_StrEqual(argv[1], "exists")) {
        return TCL_WrongArgs(tcl, "info exists varName");
    }
    return TCL_Error(tcl, "unknown or ambiguous subcommand \"%s\": must be exists", argv[1]);
}

/* Commands: Control */

/* Runs a loop body, reporting whether the loop should stop and with what. */
static int MicroTCL_LoopBody(TCL* tcl, const char* body, TCL_Result* result) {
    *result = MicroTCL_EvalScript(tcl, body, 0, NULL);
    if (*result == TCL_BREAK) {
        *result = TCL_OK;
        return 1;
    }
    if (*result == TCL_CONTINUE) {
        *result = TCL_OK;
    }
    return *result != TCL_OK;
}

static TCL_Result MicroTCL_CmdIf(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    int i = 1;
    for (;;) {
        if (i >= argc) {
            return TCL_Error(tcl, "wrong # args: no expression after \"%s\" argument", argv[i - 1]);
        }
        const char* condition = argv[i++];
        if (i < argc && MicroTCL_StrEqual(argv[i], "then")) {
            i++;
        }
        if (i >= argc) {
            return TCL_Error(tcl, "wrong # args: no script following \"%s\" argument", argv[i - 1]);
        }
        const char* body = argv[i++];
        int truth = 0;
        TCL_Result result = MicroTCL_Condition(tcl, condition, &truth);
        if (result != TCL_OK) {
            return result;
        }
        if (truth) {
            return MicroTCL_EvalScript(tcl, body, 0, NULL);
        }
        if (i >= argc) {
            return TCL_SetResult(tcl, "");
        }
        if (MicroTCL_StrEqual(argv[i], "elseif")) {
            i++;
            continue;
        }
        if (MicroTCL_StrEqual(argv[i], "else")) {
            i++;
            if (i >= argc) {
                return TCL_Error(tcl, "wrong # args: no script following \"else\" argument");
            }
        }
        if (i != argc - 1) {
            return TCL_Error(tcl, "wrong # args: extra words after \"else\" clause in \"if\" command");
        }
        return MicroTCL_EvalScript(tcl, argv[i], 0, NULL);
    }
}

static TCL_Result MicroTCL_CmdWhile(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 3) {
        return TCL_WrongArgs(tcl, "while test command");
    }
    TCL_Result result = TCL_OK;
    for (;;) {
        int truth = 0;
        result = MicroTCL_Condition(tcl, argv[1], &truth);
        if (result != TCL_OK || !truth || MicroTCL_LoopBody(tcl, argv[2], &result)) {
            break;
        }
    }
    return (result == TCL_OK) ? TCL_SetResult(tcl, "") : result;
}

static TCL_Result MicroTCL_CmdFor(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 5) {
        return TCL_WrongArgs(tcl, "for start test next command");
    }
    TCL_Result result = MicroTCL_EvalScript(tcl, argv[1], 0, NULL);
    while (result == TCL_OK) {
        int truth = 0;
        result = MicroTCL_Condition(tcl, argv[2], &truth);
        if (result != TCL_OK || !truth || MicroTCL_LoopBody(tcl, argv[4], &result)) {
            break;
        }
        result = MicroTCL_EvalScript(tcl, argv[3], 0, NULL);
    }
    return (result == TCL_OK) ? TCL_SetResult(tcl, "") : result;
}

static TCL_Result MicroTCL_CmdForeach(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 4) {
        return TCL_WrongArgs(tcl, "foreach varList list command");
    }
    int names = 0;
    int count = 0;
    char** vars = TCL_SplitList(tcl, argv[1], &names);
    if (vars == NULL) {
        return TCL_ERROR;
    }
    if (names == 0) {
        MICROTCL_FREE(vars);
        return TCL_Error(tcl, "foreach varlist is empty");
    }
    char** items = TCL_SplitList(tcl, argv[2], &count);
    if (items == NULL) {
        MICROTCL_FREE(vars);
        return TCL_ERROR;
    }

    TCL_Result result = TCL_OK;
    for (int i = 0; i < count; i += names) {
        for (int j = 0; j < names && result == TCL_OK; j++) {
            result = TCL_SetVar(tcl, vars[j], (i + j < count) ? items[i + j] : "");
        }
        if (result != TCL_OK || MicroTCL_LoopBody(tcl, argv[3], &result)) {
            break;
        }
    }
    MICROTCL_FREE(vars);
    MICROTCL_FREE(items);
    return (result == TCL_OK) ? TCL_SetResult(tcl, "") : result;
}

static TCL_Result MicroTCL_CmdBreak(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 1) {
        return TCL_WrongArgs(tcl, argv[0]);
    }
    return (argv[0][0] == 'b') ? TCL_BREAK : TCL_CONTINUE;
}

static TCL_Result MicroTCL_CmdReturn(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc > 2) {
        return TCL_WrongArgs(tcl, "return ?result?");
    }
    if (TCL_SetResult(tcl, (argc == 2) ? argv[1] : "") != TCL_OK) {
        return TCL_ERROR;
    }
    return TCL_RETURN;
}

static TCL_Result MicroTCL_CmdProc(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 4) {
        return TCL_WrongArgs(tcl, "proc name args body");
    }

    // Check the arguments now, rather than at each call.
    int count = 0;
    char** params = TCL_SplitList(tcl, argv[2], &count);
    if (params == NULL) {
        return TCL_ERROR;
    }
    for (int i = 0; i < count; i++) {
        int parts = 0;
        char** param = TCL_SplitList(tcl, params[i], &parts);
        if (param == NULL || parts < 1 || parts > 2) {
            MICROTCL_FREE(param);
            MICROTCL_FREE(params);
            return TCL_Error(tcl, "procedure \"%s\" has argument with no name", argv[1]);
        }
        MICROTCL_FREE(param);
    }
    MICROTCL_FREE(params);

    MicroTCL_Proc* proc = (MicroTCL_Proc*)MICROTCL_MALLOC(sizeof(MicroTCL_Proc));
    if (proc == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    proc->name = MicroTCL_StrDup(argv[1], MICROTCL_STRLEN(argv[1]));
    proc->args = MicroTCL_StrDup(argv[2], MICROTCL_STRLEN(argv[2]));
    proc->body = MicroTCL_StrDup(argv[3], MICROTCL_STRLEN(argv[3]));
    proc->references = 1;
    if (proc->name == NULL || proc->args == NULL || proc->body == NULL || TCL_CreateCommand(tcl, argv[1], MicroTCL_CallProc, proc, MicroTCL_ReleaseProc) != TCL_OK) {
        MicroTCL_ReleaseProc(proc);
        return MicroTCL_OutOfMemory(tcl);
    }
    return TCL_SetResult(tcl, "");
}

/* Joins the arguments with spaces, trimming each, like Tcl's concat. */
static char* MicroTCL_Concat(TCL* tcl, int argc, const char* argv[]) {
    MicroTCL_String text = MicroTCL_StringNew(tcl);
    int ok = MicroTCL_StringReserve(&text, 0);
    for (int i = 0; i < argc && ok; i++) {
        const char* start = argv[i];
        while (MicroTCL_IsSpace(*start) || *start == '\n') {
            start++;
        }
        const char* end = start + MICROTCL_STRLEN(start);
        while (end > start && (MicroTCL_IsSpace(end[-1]) || end[-1] == '\n')) {
            end--;
        }
        if (end == start) {
            continue;
        }
        if (text.length > 0) {
            ok = MicroTCL_StringAppendChar(&text, ' ');
        }
        ok = ok && MicroTCL_StringAppend(&text, start, (size_t)(end - start));
    }
    if (!ok) {
        MicroTCL_StringFree(&text);
        return NULL;
    }
    text.data[text.length] = '\0';
    return MicroTCL_StringTake(&text);
}

static TCL_Result MicroTCL_CmdEval(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "eval arg ?arg ...?");
    }
    char* script = MicroTCL_Concat(tcl, argc - 1, argv + 1);
    if (script == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    TCL_Result result = MicroTCL_EvalScript(tcl, script, 0, NULL);
    MICROTCL_FREE(script);
    return result;
}

static TCL_Result MicroTCL_CmdExpr(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "expr arg ?arg ...?");
    }
    char* expression = MicroTCL_Concat(tcl, argc - 1, argv + 1);
    if (expression == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    TCL_Result result = TCL_EvalExpr(tcl, expression);
    MICROTCL_FREE(expression);
    return result;
}

static TCL_Result MicroTCL_CmdCatch(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2 && argc != 3) {
        return TCL_WrongArgs(tcl, "catch script ?resultVarName?");
    }
    TCL_Result code = MicroTCL_EvalScript(tcl, argv[1], 0, NULL);
    if (MicroTCL_LimitExceeded(tcl)) {
        // Otherwise a script could catch being stopped, and look like it finished.
        return TCL_Error(tcl, "command count limit exceeded");
    }
    if (argc == 3 && TCL_SetVar(tcl, argv[2], MicroTCL_StringText(&tcl->result)) != TCL_OK) {
        return TCL_ERROR;
    }
    return TCL_SetResultInt(tcl, (int)code);
}

static TCL_Result MicroTCL_CmdError(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2) {
        return TCL_WrongArgs(tcl, "error message");
    }
    TCL_SetResult(tcl, argv[1]);
    return TCL_ERROR;
}

static TCL_Result MicroTCL_CmdPuts(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    int newline = 1;
    int i = 1;
    if (argc > 2 && MicroTCL_StrEqual(argv[1], "-nonewline")) {
        newline = 0;
        i++;
    }
    // A channel, like stdout, is accepted and ignored, as the output goes to TCL_SetOutput().
    if (argc - i == 2) {
        i++;
    }
    if (argc - i != 1) {
        return TCL_WrongArgs(tcl, "puts ?-nonewline? ?channelId? string");
    }
    if (tcl->output != NULL) {
        tcl->output(tcl, argv[i], MICROTCL_STRLEN(argv[i]), tcl->outputUserData);
        if (newline) {
            tcl->output(tcl, "\n", 1, tcl->outputUserData);
        }
    }
    return TCL_SetResult(tcl, "");
}

#ifndef MICROTCL_NO_FORMAT
/* Commands: format */

typedef struct MicroTCL_FormatSpec {
    int left;
    int plus;
    int space;
    int zero;
    int alternate;
    int width;
    int precision; /* -1 when there isn't one. */
    char size; /* 'h' for 16 bits, or 0 for an int. */
} MicroTCL_FormatSpec;

static int MicroTCL_StringAppendRepeat(MicroTCL_String* string, char c, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (!MicroTCL_StringAppendChar(string, c)) {
            return 0;
        }
    }
    return 1;
}

/*
 * Appends the prefix, the zeros and then the text, padded to the field width in characters.
 * Like Tcl, the 0 flag pads whole numbers with zeros after their sign, and pads other text with
 * zeros on whichever side the spaces would go.
 */
static int MicroTCL_FormatField(MicroTCL_String* out, const MicroTCL_FormatSpec* spec, const char* prefix, size_t zeros, const char* text, size_t length, int isInt) {
    size_t prefixLength = MICROTCL_STRLEN(prefix);
    size_t count = prefixLength + zeros;
    for (size_t i = 0; i < length; i++) {
        count += ((unsigned char)text[i] & 0xC0) != 0x80;
    }
    size_t padding = ((size_t)spec->width > count) ? (size_t)spec->width - count : 0;
    char pad = ' ';
    if (spec->zero && !isInt) {
        pad = '0';
    }
    else if (spec->zero && spec->precision < 0) {
        zeros += padding;
        padding = 0;
    }
    if (!MicroTCL_StringReserve(out, prefixLength + zeros + length + padding)) {
        return 0;
    }
    return (spec->left || MicroTCL_StringAppendRepeat(out, pad, padding)) &&
        MicroTCL_StringAppend(out, prefix, prefixLength) &&
        MicroTCL_StringAppendRepeat(out, '0', zeros) &&
        MicroTCL_StringAppend(out, text, length) &&
        (!spec->left || MicroTCL_StringAppendRepeat(out, pad, padding));
}

/* Formats a whole number, which wraps to 16 bits with h, like Tcl. */
static int MicroTCL_FormatInt(MicroTCL_String* out, const MicroTCL_FormatSpec* spec, char conversion, int value) {
    int isSigned = conversion == 'd' || conversion == 'i';
    unsigned int magnitude = (unsigned int)value;
    int negative = 0;
    if (spec->size == 'h') {
        magnitude &= 0xFFFFU;
        if (isSigned && (magnitude & 0x8000U) != 0) {
            negative = 1;
            magnitude = 0xFFFFU - magnitude + 1U;
        }
    }
    else if (isSigned && value < 0) {
        negative = 1;
        magnitude = 0U - magnitude;
    }

    unsigned int base = 10;
    const char* prefix = negative ? "-" : (isSigned && spec->plus) ? "+" : (isSigned && spec->space) ? " " : "";
    if (conversion == 'o') {
        base = 8;
        prefix = (spec->alternate && magnitude != 0) ? "0o" : "";
    }
    else if (conversion == 'x' || conversion == 'X') {
        base = 16;
        prefix = (spec->alternate && magnitude != 0) ? ((conversion == 'X') ? "0X" : "0x") : "";
    }
    else if (conversion == 'p') {
        base = 16;
        prefix = "0x";
    }
    else if (conversion == 'b') {
        base = 2;
        prefix = (spec->alternate && magnitude != 0) ? "0b" : "";
    }

    const char* set = (conversion == 'X') ? "0123456789ABCDEF" : "0123456789abcdef";
    char digits[64];
    size_t length = 0;
    do {
        digits[sizeof(digits) - ++length] = set[magnitude % base];
        magnitude /= base;
    } while (magnitude != 0);
    size_t zeros = ((size_t)spec->precision > length && spec->precision > 0) ? (size_t)spec->precision - length : 0;
    return MicroTCL_FormatField(out, spec, prefix, zeros, digits + sizeof(digits) - length, length, 1);
}

#ifndef MICROTCL_NO_FLOAT
/* Formats a floating-point number through MICROTCL_VSNPRINTF, which handles every flag. */
static int MicroTCL_FormatFieldFloat(MicroTCL_String* out, const MicroTCL_FormatSpec* spec, char conversion, float value) {
    char format[12];
    size_t i = 0;
    format[i++] = '%';
    if (spec->left) {
        format[i++] = '-';
    }
    if (spec->plus) {
        format[i++] = '+';
    }
    if (spec->space) {
        format[i++] = ' ';
    }
    if (spec->zero) {
        format[i++] = '0';
    }
    if (spec->alternate) {
        format[i++] = '#';
    }
    format[i++] = '*';
    format[i++] = '.';
    format[i++] = '*';
    format[i++] = conversion;
    format[i] = '\0';
    int length = MicroTCL_Format(NULL, 0, format, spec->width, spec->precision, (double)value);
    if (length < 0 || !MicroTCL_StringReserve(out, (size_t)length)) {
        return 0;
    }
    MicroTCL_Format(out->data + out->length, (size_t)length + 1, format, spec->width, spec->precision, (double)value);
    out->length += (size_t)length;
    return 1;
}

#endif

/* Reads a field width or precision, which can't be larger than an int. */
static int MicroTCL_FormatNumber(const char** p, int* value) {
    *value = 0;
    while (MicroTCL_IsDigit(**p)) {
        if (*value > (INT_MAX - 9) / 10) {
            return 0;
        }
        *value = *value * 10 + (**p - '0');
        (*p)++;
    }
    return 1;
}

static TCL_Result MicroTCL_CmdFormat(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "format formatString ?arg ...?");
    }
    MicroTCL_String out = MicroTCL_StringNew(tcl);
    TCL_Result result = TCL_OK;
    int next = 2;
    int positional = -1; /* Whether conversions use %n$, which can't be mixed with plain ones. */
    const char* p = argv[1];
    while (*p != '\0' && result == TCL_OK) {
        if (*p != '%' || p[1] == '%') {
            const char* start = p;
            p += (*p == '%') ? 2 : 1;
            while (*p != '\0' && *p != '%') {
                p++;
            }
            size_t length = (size_t)(p - start) - (*start == '%');
            if (!MicroTCL_StringAppend(&out, start + (*start == '%'), length)) {
                result = MicroTCL_OutOfMemory(tcl);
            }
            continue;
        }
        p++;

        // An XPG position, like %2$s.
        const char* digits = p;
        int number = 0;
        if (!MicroTCL_FormatNumber(&p, &number)) {
            result = TCL_Error(tcl, "field width or precision too large");
            break;
        }
        int isPosition = p != digits && *p == '$';
        if (positional == (isPosition ? 0 : 1)) {
            result = TCL_Error(tcl, "cannot mix \"%%\" and \"%%n$\" conversion specifiers");
            break;
        }
        positional = isPosition;
        if (isPosition) {
            if (number < 1 || number > argc - 2) {
                result = TCL_Error(tcl, "\"%%n$\" argument index out of range");
                break;
            }
            next = number + 1;
            p++;
        }
        else {
            p = digits;
        }

        MicroTCL_FormatSpec spec = {0, 0, 0, 0, 0, 0, -1, 0};
        for (;; p++) {
            if (*p == '-') {
                spec.left = 1;
            }
            else if (*p == '+') {
                spec.plus = 1;
            }
            else if (*p == ' ') {
                spec.space = 1;
            }
            else if (*p == '0') {
                spec.zero = 1;
            }
            else if (*p == '#') {
                spec.alternate = 1;
            }
            else {
                break;
            }
        }

        int star = 0;
        int ok = 1;
        if (*p == '*') {
            p++;
            if (next >= argc) {
                result = TCL_Error(tcl, "not enough arguments for all format specifiers");
                break;
            }
            if (TCL_ParseInt(tcl, argv[next++], &star) != TCL_OK) {
                result = TCL_ERROR;
                break;
            }
            ok = star != INT_MIN;
            spec.left |= star < 0;
            spec.width = ok ? ((star < 0) ? -star : star) : 0;
        }
        else {
            ok = MicroTCL_FormatNumber(&p, &spec.width);
        }
        if (ok && *p == '.') {
            p++;
            if (*p == '*') {
                p++;
                if (next >= argc) {
                    result = TCL_Error(tcl, "not enough arguments for all format specifiers");
                    break;
                }
                if (TCL_ParseInt(tcl, argv[next++], &star) != TCL_OK) {
                    result = TCL_ERROR;
                    break;
                }
                spec.precision = (star < 0) ? 0 : star;
            }
            else {
                ok = MicroTCL_FormatNumber(&p, &spec.precision);
            }
        }
        if (!ok) {
            result = TCL_Error(tcl, "field width or precision too large");
            break;
        }

        if (*p == 'h') {
            spec.size = 'h';
            p++;
        }
        else if (*p == 'l' || *p == 'L' || *p == 'q' || *p == 'j' || *p == 'z' || *p == 't') {
            // Accepted for Tcl's sake, though numbers are always ints.
            p += (p[0] == 'l' && p[1] == 'l') ? 2 : 1;
        }

        if (next >= argc) {
            result = TCL_Error(tcl, "not enough arguments for all format specifiers");
            break;
        }
        const char* arg = argv[next++];
        char conversion = *p;
        int value = 0;
        switch (conversion) {
            case '\0':
                result = TCL_Error(tcl, "format string ended in middle of field specifier");
                break;
            case 'd':
            case 'i':
            case 'u':
            case 'o':
            case 'x':
            case 'X':
            case 'b':
            case 'p':
                if (TCL_ParseInt(tcl, arg, &value) != TCL_OK) {
                    result = TCL_ERROR;
                    break;
                }
                if (!MicroTCL_FormatInt(&out, &spec, conversion, value)) {
                    result = MicroTCL_OutOfMemory(tcl);
                }
                break;
            case 'c': {
                if (TCL_ParseInt(tcl, arg, &value) != TCL_OK) {
                    result = TCL_ERROR;
                    break;
                }
                MicroTCL_String character = MicroTCL_StringNew(tcl);
                spec.precision = -1;
                if (!MicroTCL_StringAppendUtf8(&character, (value < 0 || (unsigned long)value > 0x10FFFFUL) ? 0xFFFDUL : (unsigned long)value) ||
                    !MicroTCL_FormatField(&out, &spec, "", 0, character.data, character.length, 0)) {
                    result = MicroTCL_OutOfMemory(tcl);
                }
                MicroTCL_StringFree(&character);
                break;
            }
            case 's': {
                // The precision is the most characters to use.
                size_t length = 0;
                size_t count = 0;
                while (arg[length] != '\0') {
                    if (((unsigned char)arg[length] & 0xC0) != 0x80 && spec.precision >= 0 && count++ == (size_t)spec.precision) {
                        break;
                    }
                    length++;
                }
                if (!MicroTCL_FormatField(&out, &spec, "", 0, arg, length, 0)) {
                    result = MicroTCL_OutOfMemory(tcl);
                }
                break;
            }
#ifndef MICROTCL_NO_FLOAT
            case 'f':
            case 'e':
            case 'E':
            case 'g':
            case 'G':
            case 'a':
            case 'A': {
                float real = 0.0f;
                if (TCL_ParseFloat(tcl, arg, &real) != TCL_OK) {
                    result = TCL_ERROR;
                    break;
                }
                if (!MicroTCL_FormatFieldFloat(&out, &spec, conversion, real)) {
                    result = MicroTCL_OutOfMemory(tcl);
                }
                break;
            }
#endif
            default: {
                int length = 1;
                while (((unsigned char)p[length] & 0xC0) == 0x80) {
                    length++;
                }
                result = TCL_Error(tcl, "bad field specifier \"%.*s\"", length, p);
                break;
            }
        }
        if (conversion != '\0') {
            p++;
        }
    }
    if (result == TCL_OK) {
        result = MicroTCL_SetResultLength(tcl, MicroTCL_StringText(&out), out.length);
    }
    MicroTCL_StringFree(&out);
    return result;
}

#endif

static TCL_Result MicroTCL_CmdGets(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2 && argc != 3) {
        return TCL_WrongArgs(tcl, "gets channel ?varName?");
    }
    // Only stdin, which is read through TCL_SetInput().
    if (MicroTCL_StrEqual(argv[1], "stdout") || MicroTCL_StrEqual(argv[1], "stderr")) {
        return TCL_Error(tcl, "channel \"%s\" wasn't opened for reading", argv[1]);
    }
    if (!MicroTCL_StrEqual(argv[1], "stdin")) {
        return TCL_Error(tcl, "can not find channel named \"%s\"", argv[1]);
    }

    // A line can take more than one read, until it ends with a newline, or the input ends.
    MicroTCL_String line = MicroTCL_StringNew(tcl);
    char buffer[256];
    int ended = 1;
    for (;;) {
        size_t length = (tcl->input != NULL) ? tcl->input(tcl, buffer, sizeof(buffer), tcl->inputUserData) : 0;
        if (length == 0) {
            break;
        }
        ended = 0;
        length = (length > sizeof(buffer)) ? sizeof(buffer) : length;
        int newline = buffer[length - 1] == '\n';
        if (!MicroTCL_StringAppend(&line, buffer, length - (size_t)newline)) {
            MicroTCL_StringFree(&line);
            return MicroTCL_OutOfMemory(tcl);
        }
        if (newline) {
            // Windows line endings, too.
            if (line.length > 0 && line.data[line.length - 1] == '\r') {
                line.data[--line.length] = '\0';
            }
            break;
        }
    }

    // With a variable, the line goes in it, and the result is its length, or -1 at the end.
    TCL_Result result = TCL_OK;
    if (argc == 3) {
        result = TCL_SetVar(tcl, argv[2], MicroTCL_StringText(&line));
        if (result == TCL_OK) {
            result = TCL_SetResultInt(tcl, ended ? -1 : (int)line.length);
        }
    }
    else {
        result = MicroTCL_SetResultLength(tcl, MicroTCL_StringText(&line), line.length);
    }
    MicroTCL_StringFree(&line);
    return result;
}

#ifndef MICROTCL_NO_LISTS
/* Commands: Lists */

static TCL_Result MicroTCL_CmdList(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    return MicroTCL_SetResultList(tcl, argc - 1, argv + 1);
}

static TCL_Result MicroTCL_CmdLlength(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2) {
        return TCL_WrongArgs(tcl, "llength list");
    }
    int count = 0;
    char** items = TCL_SplitList(tcl, argv[1], &count);
    if (items == NULL) {
        return TCL_ERROR;
    }
    MICROTCL_FREE(items);
    return TCL_SetResultInt(tcl, count);
}

static TCL_Result MicroTCL_CmdLindex(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc == 2) {
        return TCL_SetResult(tcl, argv[1]);
    }
    if (argc != 3) {
        return TCL_WrongArgs(tcl, "lindex list ?index?");
    }
    int count = 0;
    char** items = TCL_SplitList(tcl, argv[1], &count);
    if (items == NULL) {
        return TCL_ERROR;
    }
    int index = 0;
    TCL_Result result = MicroTCL_GetIndex(tcl, argv[2], count, &index);
    if (result == TCL_OK) {
        result = TCL_SetResult(tcl, (index >= 0 && index < count) ? items[index] : "");
    }
    MICROTCL_FREE(items);
    return result;
}

static TCL_Result MicroTCL_CmdLrange(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 4) {
        return TCL_WrongArgs(tcl, "lrange list first last");
    }
    int count = 0;
    char** items = TCL_SplitList(tcl, argv[1], &count);
    if (items == NULL) {
        return TCL_ERROR;
    }
    int first = 0;
    int last = 0;
    TCL_Result result = MicroTCL_GetIndex(tcl, argv[2], count, &first);
    if (result == TCL_OK) {
        result = MicroTCL_GetIndex(tcl, argv[3], count, &last);
    }
    if (result == TCL_OK) {
        first = (first < 0) ? 0 : first;
        last = (last >= count) ? count - 1 : last;
        result = (first > last) ? TCL_SetResult(tcl, "") : MicroTCL_SetResultList(tcl, (int)(last - first + 1), (const char* const*)items + first);
    }
    MICROTCL_FREE(items);
    return result;
}

static TCL_Result MicroTCL_CmdLassign(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "lassign list ?varName ...?");
    }
    int count = 0;
    char** items = TCL_SplitList(tcl, argv[1], &count);
    if (items == NULL) {
        return TCL_ERROR;
    }
    // Variables past the end of the list are set to "", and the elements left over are the result.
    TCL_Result result = TCL_OK;
    int i = 0;
    for (; i < argc - 2 && result == TCL_OK; i++) {
        result = TCL_SetVar(tcl, argv[i + 2], (i < count) ? items[i] : "");
    }
    if (result == TCL_OK) {
        result = (i < count) ? MicroTCL_SetResultList(tcl, count - i, (const char* const*)items + i) : TCL_SetResult(tcl, "");
    }
    MICROTCL_FREE(items);
    return result;
}

static TCL_Result MicroTCL_CmdLappend(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 2) {
        return TCL_WrongArgs(tcl, "lappend varName ?value ...?");
    }
    MicroTCL_String list = MicroTCL_StringNew(tcl);
    const char* current = TCL_GetVar(tcl, argv[1]);
    int ok = MicroTCL_StringAppendText(&list, current != NULL ? current : "");
    for (int i = 2; i < argc && ok; i++) {
        ok = MicroTCL_ListAppend(&list, argv[i]);
    }
    TCL_Result result = ok ? TCL_SetVar(tcl, argv[1], MicroTCL_StringText(&list)) : MicroTCL_OutOfMemory(tcl);
    if (result == TCL_OK) {
        result = TCL_SetResult(tcl, MicroTCL_StringText(&list));
    }
    MicroTCL_StringFree(&list);
    return result;
}

static TCL_Result MicroTCL_CmdConcat(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    char* text = MicroTCL_Concat(tcl, argc - 1, argv + 1);
    if (text == NULL) {
        return MicroTCL_OutOfMemory(tcl);
    }
    TCL_Result result = TCL_SetResult(tcl, text);
    MICROTCL_FREE(text);
    return result;
}

static TCL_Result MicroTCL_CmdJoin(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2 && argc != 3) {
        return TCL_WrongArgs(tcl, "join list ?joinString?");
    }
    int count = 0;
    char** items = TCL_SplitList(tcl, argv[1], &count);
    if (items == NULL) {
        return TCL_ERROR;
    }
    const char* separator = (argc == 3) ? argv[2] : " ";
    MicroTCL_String text = MicroTCL_StringNew(tcl);
    int ok = 1;
    for (int i = 0; i < count && ok; i++) {
        ok = (i == 0 || MicroTCL_StringAppendText(&text, separator)) && MicroTCL_StringAppendText(&text, items[i]);
    }
    MICROTCL_FREE(items);
    TCL_Result result = ok ? TCL_SetResult(tcl, MicroTCL_StringText(&text)) : MicroTCL_OutOfMemory(tcl);
    MicroTCL_StringFree(&text);
    return result;
}

static TCL_Result MicroTCL_CmdSplit(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc != 2 && argc != 3) {
        return TCL_WrongArgs(tcl, "split string ?splitChars?");
    }
    const char* text = argv[1];
    const char* separators = (argc == 3) ? argv[2] : " \t\n\r";
    size_t separatorCount = MICROTCL_STRLEN(separators);
    MicroTCL_String list = MicroTCL_StringNew(tcl);
    int ok = 1;
    if (*text == '\0') {
        return TCL_SetResult(tcl, "");
    }
    if (separatorCount == 0) {
        // Every character is an element.
        for (const char* c = text; *c != '\0' && ok; c++) {
            char element[2] = {*c, '\0'};
            ok = MicroTCL_ListAppend(&list, element);
        }
    }
    else {
        const char* start = text;
        for (const char* c = text;; c++) {
            int split = *c == '\0';
            for (size_t i = 0; i < separatorCount && !split; i++) {
                split = *c == separators[i];
            }
            if (!split) {
                continue;
            }
            char* element = MicroTCL_StrDup(start, (size_t)(c - start));
            ok = element != NULL && MicroTCL_ListAppend(&list, element);
            MICROTCL_FREE(element);
            if (*c == '\0' || !ok) {
                break;
            }
            start = c + 1;
        }
    }
    TCL_Result result = ok ? TCL_SetResult(tcl, MicroTCL_StringText(&list)) : MicroTCL_OutOfMemory(tcl);
    MicroTCL_StringFree(&list);
    return result;
}

#endif

#ifndef MICROTCL_NO_STRING
/* Commands: Strings */

/* Matches a glob pattern, with *, ?, [chars] and \escapes, like Tcl's string match. */
static int MicroTCL_GlobMatch(const char* pattern, const char* text) {
    while (*pattern != '\0') {
        if (*pattern == '*') {
            while (*pattern == '*') {
                pattern++;
            }
            if (*pattern == '\0') {
                return 1;
            }
            for (; *text != '\0'; text++) {
                if (MicroTCL_GlobMatch(pattern, text)) {
                    return 1;
                }
            }
            return 0;
        }
        if (*text == '\0') {
            return 0;
        }
        if (*pattern == '?') {
            pattern++;
            text++;
            continue;
        }
        if (*pattern == '[') {
            pattern++;
            int matched = 0;
            while (*pattern != '\0' && *pattern != ']') {
                char low = *pattern++;
                char high = low;
                if (*pattern == '-' && pattern[1] != '\0' && pattern[1] != ']') {
                    high = pattern[1];
                    pattern += 2;
                }
                if (low > high) {
                    char swap = low;
                    low = high;
                    high = swap;
                }
                if (*text >= low && *text <= high) {
                    matched = 1;
                }
            }
            if (!matched) {
                return 0;
            }
            pattern += (*pattern == ']') ? 1 : 0;
            text++;
            continue;
        }
        if (*pattern == '\\' && pattern[1] != '\0') {
            pattern++;
        }
        if (*pattern != *text) {
            return 0;
        }
        pattern++;
        text++;
    }
    return *text == '\0';
}

/* Whether the character is one of the characters to trim. */
static int MicroTCL_InSet(char c, const char* set) {
    for (; *set != '\0'; set++) {
        if (*set == c) {
            return 1;
        }
    }
    return 0;
}

static TCL_Result MicroTCL_CmdString(TCL* tcl, int argc, const char* argv[], void* userdata) {
    (void)userdata;
    if (argc < 3) {
        return TCL_WrongArgs(tcl, "string subcommand ?arg ...?");
    }
    const char* command = argv[1];
    const char* text = argv[2];
    // Strings are at most MICROTCL_MAX_STRING bytes, which fits in an int.
    int length = (int)MICROTCL_STRLEN(text);

    if (MicroTCL_StrEqual(command, "length") && argc == 3) {
        return TCL_SetResultInt(tcl, length);
    }
    if ((MicroTCL_StrEqual(command, "equal") || MicroTCL_StrEqual(command, "compare")) && argc == 4) {
        int order = MicroTCL_StrCompare(text, argv[3]);
        return TCL_SetResultInt(tcl, (command[0] == 'e') ? order == 0 : (order < 0) ? -1 : (order > 0) ? 1 : 0);
    }
    if (MicroTCL_StrEqual(command, "index") && argc == 4) {
        int index = 0;
        if (MicroTCL_GetIndex(tcl, argv[3], length, &index) != TCL_OK) {
            return TCL_ERROR;
        }
        return (index >= 0 && index < length) ? MicroTCL_SetResultLength(tcl, text + index, 1) : TCL_SetResult(tcl, "");
    }
    if (MicroTCL_StrEqual(command, "range") && argc == 5) {
        int first = 0;
        int last = 0;
        if (MicroTCL_GetIndex(tcl, argv[3], length, &first) != TCL_OK || MicroTCL_GetIndex(tcl, argv[4], length, &last) != TCL_OK) {
            return TCL_ERROR;
        }
        first = (first < 0) ? 0 : first;
        last = (last >= length) ? length - 1 : last;
        return (first > last) ? TCL_SetResult(tcl, "") : MicroTCL_SetResultLength(tcl, text + first, (size_t)(last - first + 1));
    }
    if ((MicroTCL_StrEqual(command, "tolower") || MicroTCL_StrEqual(command, "toupper")) && argc == 3) {
        if (MicroTCL_SetResultLength(tcl, text, (size_t)length) != TCL_OK) {
            return TCL_ERROR;
        }
        for (int i = 0; i < length; i++) {
            tcl->result.data[i] = (command[2] == 'l') ? MicroTCL_ToLower(text[i]) : MicroTCL_ToUpper(text[i]);
        }
        return TCL_OK;
    }
    if ((MicroTCL_StrEqual(command, "trim") || MicroTCL_StrEqual(command, "trimleft") || MicroTCL_StrEqual(command, "trimright")) && (argc == 3 || argc == 4)) {
        const char* set = (argc == 4) ? argv[3] : " \t\n\r\v\f";
        const char* start = text;
        const char* end = text + length;
        if (!MicroTCL_StrEqual(command, "trimright")) {
            while (start < end && MicroTCL_InSet(*start, set)) {
                start++;
            }
        }
        if (!MicroTCL_StrEqual(command, "trimleft")) {
            while (end > start && MicroTCL_InSet(end[-1], set)) {
                end--;
            }
        }
        return MicroTCL_SetResultLength(tcl, start, (size_t)(end - start));
    }
    if ((MicroTCL_StrEqual(command, "first") || MicroTCL_StrEqual(command, "last")) && argc == 4) {
        // string first needle haystack
        const char* needle = text;
        const char* haystack = argv[3];
        size_t needleLength = (size_t)length;
        size_t haystackLength = MICROTCL_STRLEN(haystack);
        int found = -1;
        if (needleLength > 0 && needleLength <= haystackLength) {
            for (size_t i = 0; i + needleLength <= haystackLength; i++) {
                if (MICROTCL_MEMCMP(haystack + i, needle, needleLength) == 0) {
                    found = (int)i;
                    if (command[0] == 'f') {
                        break;
                    }
                }
            }
        }
        return TCL_SetResultInt(tcl, found);
    }
    if (MicroTCL_StrEqual(command, "match") && argc == 4) {
        return TCL_SetResultInt(tcl, MicroTCL_GlobMatch(text, argv[3]));
    }
    if (MicroTCL_StrEqual(command, "repeat") && argc == 4) {
        int count = 0;
        if (TCL_ParseInt(tcl, argv[3], &count) != TCL_OK) {
            return TCL_ERROR;
        }
        MicroTCL_String repeated = MicroTCL_StringNew(tcl);
        int ok = MicroTCL_StringReserve(&repeated, 0);
        for (int i = 0; i < count && ok; i++) {
            ok = MicroTCL_StringAppend(&repeated, text, (size_t)length);
        }
        TCL_Result result = ok ? TCL_SetResult(tcl, MicroTCL_StringText(&repeated)) : MicroTCL_OutOfMemory(tcl);
        MicroTCL_StringFree(&repeated);
        return result;
    }
    return TCL_Error(tcl, "unknown or ambiguous subcommand \"%s\": must be compare, equal, first, index, last, length, match, range, repeat, tolower, toupper, trim, trimleft, or trimright, with its arguments", command);
}

#endif

/* Interpreter */

MICROTCL_API TCL* TCL_Init(void) {
    TCL* tcl = (TCL*)MICROTCL_MALLOC(sizeof(TCL));
    if (tcl == NULL) {
        return NULL;
    }
    tcl->commands = NULL;
    tcl->global.vars = NULL;
    tcl->global.parent = NULL;
    tcl->frame = &tcl->global;
    tcl->result.data = NULL;
    tcl->result.length = 0;
    tcl->result.capacity = 0;
    tcl->result.limit = 0;
    tcl->depth = 0;
    tcl->depthLimit = MICROTCL_MAX_DEPTH;
    tcl->stringLimit = 0;
    tcl->commandLimit = 0;
    tcl->commandCount = 0;
    tcl->script = NULL;
    tcl->text = NULL;
    tcl->errorLine = 0;
    tcl->output = MicroTCL_DefaultOutput;
    tcl->outputUserData = NULL;
    tcl->input = MicroTCL_DefaultInput;
    tcl->inputUserData = NULL;
    tcl->userdata = NULL;

    static const struct {
        const char* name;
        TCL_CommandFunc func;
    } commands[] = {
        {"append", MicroTCL_CmdAppend},
        {"break", MicroTCL_CmdBreak},
        {"catch", MicroTCL_CmdCatch},
#ifndef MICROTCL_NO_LISTS
        {"concat", MicroTCL_CmdConcat},
#endif
        {"continue", MicroTCL_CmdBreak},
        {"error", MicroTCL_CmdError},
        {"eval", MicroTCL_CmdEval},
        {"expr", MicroTCL_CmdExpr},
        {"for", MicroTCL_CmdFor},
        {"foreach", MicroTCL_CmdForeach},
#ifndef MICROTCL_NO_FORMAT
        {"format", MicroTCL_CmdFormat},
#endif
        {"gets", MicroTCL_CmdGets},
        {"global", MicroTCL_CmdGlobal},
        {"if", MicroTCL_CmdIf},
        {"incr", MicroTCL_CmdIncr},
        {"info", MicroTCL_CmdInfo},
#ifndef MICROTCL_NO_LISTS
        {"join", MicroTCL_CmdJoin},
#endif
#ifndef MICROTCL_NO_LISTS
        {"lappend", MicroTCL_CmdLappend},
#endif
#ifndef MICROTCL_NO_LISTS
        {"lassign", MicroTCL_CmdLassign},
#endif
#ifndef MICROTCL_NO_LISTS
        {"lindex", MicroTCL_CmdLindex},
#endif
#ifndef MICROTCL_NO_LISTS
        {"list", MicroTCL_CmdList},
#endif
#ifndef MICROTCL_NO_LISTS
        {"llength", MicroTCL_CmdLlength},
#endif
#ifndef MICROTCL_NO_LISTS
        {"lrange", MicroTCL_CmdLrange},
#endif
        {"proc", MicroTCL_CmdProc},
        {"puts", MicroTCL_CmdPuts},
        {"return", MicroTCL_CmdReturn},
        {"set", MicroTCL_CmdSet},
#ifndef MICROTCL_NO_LISTS
        {"split", MicroTCL_CmdSplit},
#endif
#ifndef MICROTCL_NO_STRING
        {"string", MicroTCL_CmdString},
#endif
        {"unset", MicroTCL_CmdUnset},
        {"while", MicroTCL_CmdWhile},
    };
    for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        if (TCL_CreateCommand(tcl, commands[i].name, commands[i].func, NULL, NULL) != TCL_OK) {
            TCL_Quit(tcl);
            return NULL;
        }
    }
    return tcl;
}

MICROTCL_API void TCL_Quit(TCL* tcl) {
    if (tcl == NULL) {
        return;
    }
    while (tcl->commands != NULL) {
        TCL_DeleteCommand(tcl, tcl->commands->name);
    }
    MicroTCL_FreeVars(&tcl->global);
    MicroTCL_StringFree(&tcl->result);
    MICROTCL_FREE(tcl);
}

#ifdef __cplusplus
}
#endif

#endif /* MICROTCL_IMPLEMENTATION_ONCE */
#endif /* MICROTCL_IMPLEMENTATION */
