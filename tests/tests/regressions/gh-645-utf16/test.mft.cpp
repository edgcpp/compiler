//type:fn
//options_all:--c++17 --g++ --gnu_version=150000
//options:-DDEFAULT_READER:-d-src_no_blocks:-d-src_read_1,-src_span_1:-d-src_read_3,-src_windows_1:-d-src_read_7,-src_windows_1,-src_window_stress:-d-src_read_17,-src_span_7,-src_windows_2,-src_window_stress
//script:./make_headers_and_compile
//require:#define DEBUG 1
//require:#define UNICODE_SOURCE_SUPPORTED 1
//remark: UTF-16 encoded headers read in blocks and in small blocks

// The script generates utf16le.h, which includes utf16be.h, which includes
// plain.h (UTF-8).  The UTF-16 headers contain characters outside the basic
// multilingual plane (encoded as surrogate pairs), which the small blocks
// read with the debug options split.  Lines 101 and 201 of the headers,
// whose positions are recorded to reread source lines, start with non-ASCII
// characters, and the errors in the function templates are diagnosed at the
// end of the primary file, with source lines reread from the headers.

#define x
#define \U0001D400
#define \u00e9
#include "utf16le.h"
static_assert(le_101 == 101 && le_201 == 201 && le_end == 340, "");
static_assert(be_101 == 101 && be_201 == 201 && be_end == 340, "");
static_assert(plain_end == 2, "");
static_assert(sizeof(le_s) == 10 && sizeof(be_s) == 10, "");
static_assert(sizeof(plain_s) == 10, "");
static_assert(sizeof(le_long) == 1801 && sizeof(be_long) == 1801, "");
static_assert(le_long[1799] == be_s[8] && be_long[1799] == le_s[8], "");
template int f_le(int);
template int g_le(int);
template int h_le(int);
template int f_be(int);
template int g_be(int);
template int h_be(int);
