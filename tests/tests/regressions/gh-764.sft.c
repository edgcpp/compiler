//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//remark:[GH #764] Exact constants of wide _BitInt types are still folded
// The front end holds an integer constant in 128 bits (64 bits when there is
// no __int128), and a _BitInt type can be much wider.  A constant of a wider
// _BitInt type is folded when that holds its value exactly, as in each case
// below.  gh-764-negative.sft.c has the values that it cannot hold.

#define SA(e) _Static_assert(e, #e)

typedef unsigned _BitInt(256) u256;
typedef _BitInt(256) s256;

/* Conversions. */
SA((s256)-1 < 0);
SA((u256)5 == 5);
SA((s256)(u256)7 == 7);
SA((unsigned char)(u256)0x1ffuwb == 0xff);
SA((s256)1e15 == 1000000000000000);

/* Arithmetic. */
SA((u256)5 + 3 == 8);
SA((u256)8 - 3 == 5);
SA((s256)3 - 8 == -5);
SA((u256)6 * 7 == 42);
SA((s256)-6 * 7 == -42);
SA((u256)42 / 5 == 8);
SA((s256)-42 % 5 == -2);
SA(-(s256)5 == -5);
SA(-(u256)0 == 0);
SA(~(s256)0 == -1);

/* Shifts, including counts beyond the width of the holder. */
SA(((u256)1 << 62) == 0x4000000000000000uwb);
SA(((s256)-1 << 4) == -16);
SA(((s256)-16 >> 200) == -1);
SA(((u256)0x7fffffffffffffffuwb >> 200) == 0);
SA(((u256)0 << 200) == 0);

/* File-scope initializers. */
s256 minus_one = -1;
u256 eight = (u256)5 + 3;

#ifdef __SIZEOF_INT128__
/* The 128-bit boundary. */
SA((u256)0xffffffffffffffffffffffffffffffffuwb ==
   0xffffffffffffffffffffffffffffffffuwb);
SA(((u256)1 << 127) == 0x80000000000000000000000000000000uwb);
SA(0x7fffffffffffffffffffffffffffffffwb > 0);
SA((unsigned _BitInt(128))-1 == 0xffffffffffffffffffffffffffffffffuwb);
SA((s256)-170141183460469231731687303715884105727wb - 1 < 0);
#endif /* __SIZEOF_INT128__ */
