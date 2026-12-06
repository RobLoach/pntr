# Used by pntr_tcl_test.c. Sourced files are relative to this one.
clear black
source script_included.tcl
assert pixel 1 1 red
assert {[size] eq "32 16"}
nope
