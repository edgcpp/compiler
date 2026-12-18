//type:fp
//options:--c++20 --clang --clang_version=210000
//remark:[GH #764] Constant evaluation of exact wide _BitInt operations
// C++ constant evaluation does an operation on a _BitInt type wider than the
// front end's integer holder (128 bits, or 64 bits without __int128) when the
// holder can hold the exact result, also for a shift count beyond the
// holder's width.  It used to reject a left shift of a negative value that
// the holder can hold.  gh-764-constexpr-negative.sft.cpp has the operations
// whose results it cannot hold.

typedef unsigned _BitInt(256) u256;
typedef _BitInt(256) s256;

// Function calls are done by constant evaluation, not folding.
constexpr u256 shl(u256 v, int n) { return v << n; }
constexpr u256 shr(u256 v, int n) { return v >> n; }
constexpr s256 sshl(s256 v, int n) { return v << n; }
constexpr s256 sshr(s256 v, int n) { return v >> n; }
constexpr u256 conv(int v) { return v; }
constexpr u256 sconv(s256 v) { return v; }
constexpr u256 neg(u256 v) { return -v; }
constexpr s256 sneg(s256 v) { return -v; }
constexpr s256 scpl(s256 v) { return ~v; }

static_assert(shr(shl(1, 40), 40) == 1);
static_assert(shr(shl(1, 63), 63) == 1);
static_assert(shl(0, 200) == 0);
static_assert(shr(5, 200) == 0);
static_assert(sshr(-5, 200) == -1);
static_assert(sshr(sshl(-1, 40), 40) == -1);
static_assert(sshl(-3, 40) == -3 * sshl(1, 40));
static_assert(conv(5) == 5);
static_assert(sconv(7) == 7);
static_assert(neg(0) == 0);
static_assert(sneg(5) == -5);
static_assert(scpl(5) == -6);
