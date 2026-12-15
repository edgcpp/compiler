//type:fn
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//require:INT128_EXTENSIONS_ALLOWED 1
//remark:[GH #764] Wide _BitInt constants beyond the 128-bit holder
// With __int128, the front end holds an integer constant in 128 bits.  For a
// wider _BitInt type, that holds a signed value from -2**127 to 2**127-1 and
// an unsigned value up to 2**128-1.  The front end used to wrap a value
// outside that range silently, which also lost the sign of a signed value
// from 2**127 to 2**128-1.

typedef unsigned _BitInt(300) u300;
typedef _BitInt(200) s200;

_Static_assert((s200)0x80000000000000000000000000000000uwb > 0, "");  // Error.
_Static_assert(0xfffa46471e7c2dd60000000000000000wb > 0, "");         // Error.
_Static_assert((u300)0xffffffffffffffffffffffffffffffffuwb + 1 > 0,
               "");                                                 // Error.
_Static_assert((u300)0x10000000000000000uwb * 0x10000000000000000uwb > 0,
               "");                                                 // Error.
_Static_assert((s200)-170141183460469231731687303715884105727wb - 2 < 0,
               "");                                                 // Error.
_Static_assert(((s200)-170141183460469231731687303715884105727wb - 1) /
               -1 > 0, "");                                         // Error.
_Static_assert((s200)1e39 > 0, "");                                  // Error.
