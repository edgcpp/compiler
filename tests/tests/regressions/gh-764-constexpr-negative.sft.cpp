//type:fn
//options:--c++20 --clang --clang_version=210000
//remark:[GH #764] Constant evaluation of wide _BitInt values it cannot hold
// The front end holds an integer constant in 128 bits.  C++ constant
// evaluation of a shift, conversion, negation, or complement of a wider
// _BitInt type whose result does not fit used to give a wrapped value (or
// shift the 128-bit holder by 128 bits or more).  It now fails.  Each
// assertion holds for the exact value.  gh-764-constexpr.sft.cpp has the
// operations that still evaluate.

typedef unsigned _BitInt(256) u256;
typedef _BitInt(256) s256;

constexpr u256 shl(u256 v, int n) { return v << n; }
constexpr s256 sshl(s256 v, int n) { return v << n; }
constexpr u256 conv(int v) { return v; }
constexpr u256 sconv(s256 v) { return v; }
constexpr u256 neg(u256 v) { return -v; }
constexpr u256 cpl(u256 v) { return ~v; }

static_assert(((u256)1 << 128) != 0);                   // Error.
static_assert(shl(1, 200) != 0);                        // Error.
static_assert(shl(3, 127) != shl(1, 127));              // Error.
static_assert(sshl(1, 127) > 0);                        // Error.
static_assert((conv(-1) >> 200) != 0);                  // Error.
static_assert((sconv(-1) >> 200) != 0);                 // Error.
static_assert((neg(1) >> 200) != 0);                    // Error.
static_assert((cpl(0) >> 200) != 0);                    // Error.
static_assert(((u256)-1 >> 200) != 0);                  // Error.
