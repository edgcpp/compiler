//type:fp
//options:--c++20 --modules --gnu_version=130000
//remark:A line marker returning to an unentered file does not enter one

// The line marker returns to a file that was not entered (as in a broken
// preprocessed file), so it doesn't enter a file either: the module
// declaration is still in the main source file.
# 9 "stray-line-marker.cpp" 2
export module m;
export int f();
