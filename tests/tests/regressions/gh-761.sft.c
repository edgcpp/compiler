//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//require:TARG_SUPPORTS_X86_64 1
//remark:[GH #761] _BitInt layout follows the x86-64 psABI
// The size, alignment, array stride and member offsets of _BitInt(N) on
// x86-64, as gcc 15 and Clang 21 lay them out:
//
//   size:      1, 2, 4 or 8 bytes for N <= 64, the smallest that holds N
//              bits; above 64 bits, the next multiple of 8 bytes
//   alignment: the size, at most 8
//
// The front end used to make the size ceil(N/8) bytes, not a multiple of the
// alignment, and aligned every _BitInt wider than 64 bits to 16 bytes.

#define LAYOUT(N, SIZE, ALIGN)                                             \
  _Static_assert(sizeof(_BitInt(N)) == SIZE, "sizeof _BitInt(" #N ")");    \
  _Static_assert(_Alignof(_BitInt(N)) == ALIGN, "_Alignof _BitInt(" #N ")"); \
  _Static_assert(sizeof(unsigned _BitInt(N)) == SIZE,                      \
                 "sizeof unsigned _BitInt(" #N ")");                       \
  _Static_assert(_Alignof(unsigned _BitInt(N)) == ALIGN,                   \
                 "_Alignof unsigned _BitInt(" #N ")")

LAYOUT(7, 1, 1);
LAYOUT(8, 1, 1);
LAYOUT(12, 2, 2);
LAYOUT(16, 2, 2);
LAYOUT(17, 4, 4);        /* Was 3 bytes. */
LAYOUT(24, 4, 4);        /* Was 3 bytes. */
LAYOUT(25, 4, 4);
LAYOUT(32, 4, 4);
LAYOUT(33, 8, 8);        /* Was 5 bytes. */
LAYOUT(56, 8, 8);        /* Was 7 bytes. */
LAYOUT(57, 8, 8);
LAYOUT(64, 8, 8);
LAYOUT(65, 16, 8);       /* Was 9 bytes, aligned to 16. */
LAYOUT(127, 16, 8);      /* Was aligned to 16. */
LAYOUT(128, 16, 8);      /* Was aligned to 16. */
LAYOUT(129, 24, 8);      /* Was 17 bytes, aligned to 16. */
LAYOUT(192, 24, 8);      /* Was aligned to 16. */
LAYOUT(255, 32, 8);      /* Was aligned to 16. */
LAYOUT(256, 32, 8);      /* Was aligned to 16. */
LAYOUT(575, 72, 8);      /* Was aligned to 16. */
LAYOUT(8671, 1088, 8);   /* Was 1084 bytes, aligned to 16. */
LAYOUT(65535, 8192, 8);  /* Was aligned to 16. */
_Static_assert(sizeof(unsigned _BitInt(1)) == 1, "sizeof unsigned _BitInt(1)");
_Static_assert(_Alignof(unsigned _BitInt(1)) == 1,
               "_Alignof unsigned _BitInt(1)");

/* The size is a multiple of the alignment, so an array has no gaps. */
_Static_assert(sizeof(_BitInt(17)[2]) == 8, "stride of _BitInt(17)");
_Static_assert(sizeof(_BitInt(65)[2]) == 32, "stride of _BitInt(65)");
_Static_assert(sizeof(_BitInt(129)[2]) == 48, "stride of _BitInt(129)");

/* A member is aligned as an object of its type is. */
struct M17 { char c; _BitInt(17) x; char d; };
struct M64 { char c; _BitInt(64) x; char d; };
struct M65 { char c; _BitInt(65) x; int y; };
struct M129 { char c; _BitInt(129) x; char d; };
_Static_assert(__builtin_offsetof(struct M17, x) == 4, "offset in M17");
_Static_assert(sizeof(struct M17) == 12, "sizeof M17");
_Static_assert(__builtin_offsetof(struct M64, x) == 8, "offset in M64");
_Static_assert(sizeof(struct M64) == 24, "sizeof M64");
_Static_assert(__builtin_offsetof(struct M65, x) == 8, "offset in M65");
_Static_assert(__builtin_offsetof(struct M65, y) == 24, "offset y in M65");
_Static_assert(sizeof(struct M65) == 32, "sizeof M65");
_Static_assert(_Alignof(struct M65) == 8, "_Alignof M65");
_Static_assert(__builtin_offsetof(struct M129, x) == 8, "offset in M129");
_Static_assert(sizeof(struct M129) == 40, "sizeof M129");

/* A bit-field of type _BitInt(N) can be N bits wide. */
struct W {
  _BitInt(24) a : 24;
  unsigned _BitInt(17) b : 17;
  _BitInt(65) c : 65;
};

int main(void) { return 0; }
