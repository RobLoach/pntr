# Run by the pntr_tcl command line tool's test.
assert {[size] eq "20 10"}
clear white
fillcircle 10 5 4 red
assert pixel 10 5 #e62937
text 0 0 black "Hi there"
