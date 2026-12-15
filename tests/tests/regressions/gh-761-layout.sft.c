//type:rp
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//remark:[GH #761] _BitInt layout agrees with the generated code
// The front end folds sizeof and offsetof for _BitInt types, while the
// compiler of the generated C lays out the objects.  Compare the folded
// values with addresses computed at run time: array strides, member offsets
// and the size of records with _BitInt members.  The test has no
// target-specific numbers, so it checks the layout of every target.

int printf(const char *, ...);

static int errors;

#define CHECK(cond)                                                    \
  do {                                                                 \
    if (!(cond)) {                                                     \
      printf("line %d: %s\n", __LINE__, #cond);                        \
      ++errors;                                                        \
    }                                                                  \
  } while (0)

/* The distance in bytes from base to p, computed by the generated code. */
static long off(const void *p, const void *base) {
  return (const char *)p - (const char *)base;
}

/* The offset of a member, folded by the front end. */
#define OFFSETOF(T, m) ((long)__builtin_offsetof(T, m))

#define WIDTH(N, T)                                                     \
  struct S_##N { char c; T x; char d; };                                \
  struct A_##N { char c; T x[2]; };                                     \
  static T a_##N[2];                                                    \
  static struct S_##N s_##N[2];                                         \
  static struct A_##N n_##N[2];                                         \
  static void check_##N(T *a, struct S_##N *s, struct A_##N *n) {       \
    CHECK(off(&a[1], a) == (long)sizeof(T));                            \
    CHECK(off(&s->x, s) == OFFSETOF(struct S_##N, x));                  \
    CHECK(off(&s->d, s) == OFFSETOF(struct S_##N, d));                  \
    CHECK(off(&s[1], s) == (long)sizeof(struct S_##N));                 \
    CHECK(off(&n->x[1], n) == OFFSETOF(struct A_##N, x) + (long)sizeof(T)); \
    CHECK(off(&n[1], n) == (long)sizeof(struct A_##N));                 \
  }

WIDTH(7, _BitInt(7))
WIDTH(9, _BitInt(9))
WIDTH(17, _BitInt(17))
WIDTH(24, unsigned _BitInt(24))
WIDTH(33, _BitInt(33))
WIDTH(56, unsigned _BitInt(56))
WIDTH(64, _BitInt(64))
WIDTH(65, _BitInt(65))
WIDTH(96, unsigned _BitInt(96))
WIDTH(127, _BitInt(127))
WIDTH(128, unsigned _BitInt(128))
WIDTH(129, _BitInt(129))
WIDTH(255, unsigned _BitInt(255))
WIDTH(257, _BitInt(257))

/* A bit count folded by the front end equals the one computed at run time
   (only the value bits count, not the padding bits). */
static void check_bit_counts(void) {
  volatile unsigned _BitInt(17) v17 = 1;
  volatile unsigned _BitInt(24) v24 = 1;
  CHECK(__builtin_clzg((unsigned _BitInt(17))1) == __builtin_clzg(v17));
  CHECK(__builtin_clzg((unsigned _BitInt(24))1) == __builtin_clzg(v24));
  CHECK(__builtin_clzg((unsigned _BitInt(17))1) == 16);
}

int main(void) {
  check_bit_counts();
  check_7(a_7, s_7, n_7);
  check_9(a_9, s_9, n_9);
  check_17(a_17, s_17, n_17);
  check_24(a_24, s_24, n_24);
  check_33(a_33, s_33, n_33);
  check_56(a_56, s_56, n_56);
  check_64(a_64, s_64, n_64);
  check_65(a_65, s_65, n_65);
  check_96(a_96, s_96, n_96);
  check_127(a_127, s_127, n_127);
  check_128(a_128, s_128, n_128);
  check_129(a_129, s_129, n_129);
  check_255(a_255, s_255, n_255);
  check_257(a_257, s_257, n_257);
  return errors != 0;
}
