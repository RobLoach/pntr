# pntr_test
add_executable(pntr_test pntr_test.c)
target_compile_options(pntr_test PRIVATE -Wall -Wextra -Wconversion -Wsign-conversion)
target_link_libraries(pntr_test PUBLIC
    pntr
    #m
)

# C99 Standard
set_property(TARGET pntr_test PROPERTY C_STANDARD 99)
set_property(TARGET pntr_test PROPERTY C_STANDARD_REQUIRED TRUE)

# Strict Warnings and Errors
if(MSVC)
    target_compile_options(pntr_test PRIVATE /W4 /WX)
else()
    target_compile_options(pntr_test PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# Resources
file(GLOB resources resources/*)
set(examples_resources)
list(APPEND examples_resources ${resources})
file(COPY ${examples_resources} DESTINATION "resources/")

# Set up the test
list(APPEND CMAKE_CTEST_ARGUMENTS "--output-on-failure")
add_test(NAME pntr_test COMMAND pntr_test)

# pntr_test_examples: draws every example in examples/ and compares it with the screenshot
# committed beside it. It includes the example headers, so the examples themselves are never
# built. It runs from examples/, where they find resources/ and the screenshots are, and
# without floating point contraction, which moves a pixel on CPUs with fused multiply-add.
add_executable(pntr_test_examples pntr_test_examples.c)
target_link_libraries(pntr_test_examples PUBLIC pntr)
set_property(TARGET pntr_test_examples PROPERTY C_STANDARD 99)
set_property(TARGET pntr_test_examples PROPERTY C_STANDARD_REQUIRED TRUE)
if(MSVC)
    target_compile_options(pntr_test_examples PRIVATE /W4 /WX)
else()
    target_compile_options(pntr_test_examples PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion -ffp-contract=off)
endif()
add_test(NAME pntr_test_examples COMMAND pntr_test_examples WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../examples")
