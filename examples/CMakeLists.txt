# Resources
file(GLOB resources resources/*)
set(examples_resources)
list(APPEND examples_resources ${resources})
file(COPY ${examples_resources} DESTINATION "resources/")

# pntr_examples
add_executable(pntr_examples
    pntr_examples.c
)
target_link_libraries(pntr_examples PUBLIC
    pntr

    # Math: Define PNTR_ENABLE_MATH to use the math library
    #m
)

# pntr_examples_output
add_custom_target(pntr_examples_output
    COMMAND pntr_examples
)

# pntr_script, which runs pntr_script commands from files or stdin.
add_executable(pntr_script_cli pntr_script.c)
set_target_properties(pntr_script_cli PROPERTIES OUTPUT_NAME pntr_script)
target_link_libraries(pntr_script_cli PUBLIC pntr)
