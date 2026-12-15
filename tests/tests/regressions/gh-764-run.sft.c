//type:rp
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//remark:[GH #764] Wide _BitInt operations that are not folded run correctly
// The front end holds an integer constant in 128 bits (64 bits when there is
// no __int128).  An operation on a wider _BitInt type whose result does not
// fit is no longer folded to a wrapped value: the generated code does it.  The
// generated code also keeps the type of each _BitInt constant, and spells a
// value wider than 64 bits in a form that a C compiler takes, with no shift
// of a negative value and no literal wider than 64 bits.  The checks
// compare object bytes, or values computed from volatile variables, so that a
// wrong constant on both sides of a comparison cannot hide an error.

int printf(const char *, ...);

static int errors;

#define CHECK(cond)                                                    \
  do {                                                                 \
    if (!(cond)) {                                                     \
      printf("line %d: %s\n", __LINE__, #cond);                        \
      ++errors;                                                        \
    }                                                                  \
  } while (0)

/* The checks of types wider than 128 bits need a C compiler that has them.
   Apple clang has no _BitInt type wider than 128 bits.  Not every mode
   predefines __BITINT_MAXWIDTH__. */
#if defined(__BITINT_MAXWIDTH__) ? __BITINT_MAXWIDTH__ >= 256 : \
                                   !defined(__APPLE__)
#define WIDE_BITINT 1
typedef unsigned _BitInt(256) u256;
typedef _BitInt(256) s256;

/* Return nonzero if each of the n bytes at p has the value b. */
static int all_bytes_are(const void *p, int n, int b)
{
  const unsigned char *q = p;
  int i;
  for (i = 0; i < n; ++i) {
    if (q[i] != b) return 0;
  }
  return 1;
}
#else
#define WIDE_BITINT 0
#endif

int main(void)
{
  volatile int zero = 0, one = 1;
  unsigned _BitInt(70) w;
  _BitInt(100) x;
  unsigned _BitInt(100) y;
#if WIDE_BITINT
  volatile double big = 1e40;
  u256 v;
  s256 s;
  _BitInt(129) t;
#endif /* WIDE_BITINT */
#ifdef __SIZEOF_INT128__
  __int128 i;
#endif /* __SIZEOF_INT128__ */

#if WIDE_BITINT
  /* 2**256-1, which the front end used to fold to 2**128-1. */
  v = (u256)-1;
  CHECK(all_bytes_are(&v, sizeof v, 0xff));
  v = ~(u256)0;
  CHECK(all_bytes_are(&v, sizeof v, 0xff));
  v = -(u256)1;
  CHECK(all_bytes_are(&v, sizeof v, 0xff));
  v = (u256)0 - 1;
  CHECK(all_bytes_are(&v, sizeof v, 0xff));
  v = (u256)-5wb + 4;
  CHECK(all_bytes_are(&v, sizeof v, 0xff));

  /* 2**200, and 2**127 (which the front end used to fold to -2**127). */
  v = (u256)1 << 200;
  CHECK(v == (u256)one << 200);
  CHECK(v != zero && (v << 56) == zero);
  t = (_BitInt(129))1 << 127;
  CHECK(t > zero);
  CHECK(t == (_BitInt(129))one << 127);

  /* 1e40 is above 2**132. */
  v = (u256)1e40;
  CHECK(v == (u256)big);
  CHECK((v >> 132) == one);

  /* A negative constant of a signed type wider than 64 bits, which is
     written without shifting a negative value. */
  s = (s256)-1;
  CHECK(all_bytes_are(&s, sizeof s, 0xff));
#endif /* WIDE_BITINT */

  /* The constant 1 has type unsigned _BitInt(70), not unsigned int. */
  w = (unsigned _BitInt(70))1 << (one + 68);
  CHECK(w != zero && (w >> 69) == one);

  /* Negative constants of signed types wider than 64 bits. */
  x = ~(_BitInt(100))0;
  CHECK(x == -(_BitInt(100))one);
  x = (_BitInt(100))-5;
  CHECK(x + 5 * (_BitInt(100))one == zero);

  /* An unsigned value of 64 bits, written with an unsigned suffix. */
  y = (unsigned _BitInt(100))18446744073709551615uwb;
  CHECK(y == ((unsigned _BitInt(100))one << 64) - one);

#if defined(__SIZEOF_INT128__) && WIDE_BITINT
  /* Folded constants wider than 64 bits. */
  v = 0xffffffffffffffffffffffffffffffffuwb;
  CHECK((unsigned long long)v == 0xffffffffffffffffull);
  CHECK((unsigned long long)(v >> 64) == 0xffffffffffffffffull);
  CHECK((v >> 128) == zero);
  t = -170141183460469231731687303715884105727wb - 1;
  CHECK(t < zero);
  CHECK(t + ((_BitInt(129))one << 127) == zero);
  s = (s256)-170141183460469231731687303715884105727wb - 1;
  CHECK(s < zero);
  CHECK(s + ((s256)one << 127) == zero);
#endif /* defined(__SIZEOF_INT128__) && WIDE_BITINT */

#ifdef __SIZEOF_INT128__
  /* The same forms for __int128. */
  i = ~(__int128)0;
  CHECK(i == -(__int128)one);
  i = (__int128)-170141183460469231731687303715884105727wb - 1;
  CHECK(i < zero);
  CHECK((unsigned __int128)i == (unsigned __int128)one << 127);
#endif /* __SIZEOF_INT128__ */
  return errors != 0;
}
