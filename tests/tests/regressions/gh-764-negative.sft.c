//type:fn
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//remark:[GH #764] Constants of wide _BitInt types that cannot be folded
// The front end holds an integer constant in 128 bits (64 bits when there is
// no __int128).  It used to wrap the value of a constant of a wider _BitInt
// type silently.  It now leaves such an operation to run time (see
// gh-764-run.sft.c), so a context that needs a constant gives an error.
// gh-764-int128-negative.sft.c has the cases at the 128-bit boundary.

typedef unsigned _BitInt(256) u256;

_Static_assert((u256)-1 > 0, "");                       // Error.
_Static_assert(~(u256)0 > 0, "");                       // Error.
_Static_assert(-(u256)1 > 0, "");                       // Error.
_Static_assert((u256)0 - 1 > 0, "");                    // Error.
_Static_assert(((u256)1 << 200) > 0, "");               // Error.
_Static_assert(((_BitInt(129))1 << 127) > 0, "");       // Error.
_Static_assert((u256)1e40 > 0, "");                     // Error.
_Static_assert(0x80000000000000000000000000000000wb > 0, "");  // Error.
unsigned _BitInt(1024) a = -5wb;                        // Error.
_BitInt(256) d = 0x1p300;                               // Warning, error.
int b[(u256)-1 > 0];                                    // Error.
enum { c = (u256)-1 > 0 };                              // Error.

void f(u256 v) {
  switch (v) {
    case -1:                                            // Error.
      break;
  }
}
