//type:fp
//options:--clang:--g++:--c++23
//remark:Positions after line splices, the first followed by white space
// The logical line below is made of three physical lines, the first ending
// with a backslash followed by white space (accepted in C++23 and GNU modes).
// Once the position of the trigraph sequence (warned about, not replaced) had
// been determined, the source position for the start of the second physical
// line no longer recognized the white space entry for the first line splice,
// causing an internal error ("bad orig line modification") or a wrong column.
int a = 1;\ 
int b = 2;\
const char *s = "??=";
