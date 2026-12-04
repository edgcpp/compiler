//type:fn
//options_all:--c++17 --g++ --gnu_version=150000
//options:-d-src_no_blocks:-d-src_read_1,-src_span_1:-d-src_read_7,-src_windows_1:-d-src_read_17,-src_windows_2,-src_window_stress:-d-src_span_7,-src_windows_1,-src_window_stress:-d-src_read_3,-src_windows_1,-src_window_stats:-d-src_read_16,-src_windows_2,-src_window_stats
//source_files:chain.h
//require:#define DEBUG 1
//require:#define READ_SOURCE_FILES_IN_BLOCKS 1
//remark: Source files read in small blocks with one or two windows

// The debug options read the source files one character at a time (the
// first case), or in blocks of a few bytes, with at most one or two windows,
// so that windows are taken from the files that include the file being read,
// and reading those resumes at the recorded positions (after reopening the
// files that were closed to limit the number of open files).  The output is
// the same in each case, except for the statistics in the last two.

#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
#include "chain.h"
static_assert(after1 == 12 && after4 == 12 && after10 == 12, "");
static_assert(end1 == 19 && end4 == 504 && end10 == 19, "");
constexpr int primary_line = __LINE__;
static_assert(primary_line == 21, "");
template int f1(int);
template int g4(int);
template int f9(int);
template int g10(int);
