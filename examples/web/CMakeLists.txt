# pntr_web: draws with pntr in WebAssembly and shows the result on a canvas.
#
# Emscripten only, and kept apart from the main build so that nothing else ever needs it:
#
#     emcmake cmake -S examples/web -B build-web
#     cmake --build build-web
#     python3 -m http.server -d build-web
#
# Nothing is listed in EXPORTED_FUNCTIONS. pntr_web.c defines PNTR_API as EMSCRIPTEN_KEEPALIVE,
# so index.html can call every pntr function as Module._pntr_*().
cmake_minimum_required(VERSION 3.11)
project(pntr_web LANGUAGES C)

if (NOT EMSCRIPTEN)
    message(FATAL_ERROR "pntr_web builds with Emscripten: emcmake cmake -S examples/web -B build-web")
endif()

add_executable(pntr_web pntr_web.c)
target_include_directories(pntr_web PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_compile_options(pntr_web PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_options(pntr_web PRIVATE
    -sALLOW_MEMORY_GROWTH=1
    -sEXPORTED_RUNTIME_METHODS=HEAPU8
)

configure_file(index.html index.html COPYONLY)
