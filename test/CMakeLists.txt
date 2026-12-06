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

# pntr_script_test
add_executable(pntr_script_test pntr_script_test.c)
target_link_libraries(pntr_script_test PUBLIC pntr)
set_property(TARGET pntr_script_test PROPERTY C_STANDARD 99)
set_property(TARGET pntr_script_test PROPERTY C_STANDARD_REQUIRED TRUE)
if(MSVC)
    target_compile_options(pntr_script_test PRIVATE /W4 /WX)
else()
    target_compile_options(pntr_script_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion)
endif()
add_test(NAME pntr_script_test COMMAND pntr_script_test)

# The pntr_script command line tool, from the examples, which CI doesn't build.
add_executable(pntr_script_cli_test ../examples/pntr_script.c)
target_link_libraries(pntr_script_cli_test PUBLIC pntr)
set_property(TARGET pntr_script_cli_test PROPERTY C_STANDARD 99)
if(MSVC)
    target_compile_options(pntr_script_cli_test PRIVATE /W4 /WX)
else()
    target_compile_options(pntr_script_cli_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion)
endif()
add_test(NAME pntr_script_cli COMMAND pntr_script_cli_test --size=20x10 --fail-fast resources/script_cli.txt)
add_test(NAME pntr_script_cli_stdin COMMAND sh -c "printf 'clear red\\nassert pixel 0 0 #e62937\\nbogus\\n' | $<TARGET_FILE:pntr_script_cli_test>")
set_tests_properties(pntr_script_cli_stdin PROPERTIES PASS_REGULAR_EXPRESSION "^ok\nok\nerror: unknown command \"bogus\", see help\n$")
