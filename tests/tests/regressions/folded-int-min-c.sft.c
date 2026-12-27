//type:rp
//options:--c99:--c11:--c23:--gcc:--c11 --clang
// A folded bitwise operation whose result is the most negative value of a
// signed type must keep that type in the generated C.  Previously, the value
// was put out as a hexadecimal literal, which has an unsigned type.  Each
// failing check prints its line number.
int printf(const char *, ...);
int fails;
void check_(int b, int line) {
  if (!b) {
    printf("check on line %d failed\n", line);
    ++fails;
  }
}
#define check(b) check_(b, __LINE__)

#define INT_MAX_ ((int)(~0U >> 1))
#define LONG_MAX_ ((long)(~0UL >> 1))
#define LLONG_MAX_ ((long long)(~0ULL >> 1))

enum E { e = ~INT_MAX_ };
int global = ~INT_MAX_;

int is_min(int i) {
  switch (i) {
    case ~INT_MAX_: return 1;
  }
  return 0;
}

void test(int i, long l, long long ll) {
  /* The results of all bitwise operations. */
  check((i & ~INT_MAX_) < 0);
  check((i & (-1 ^ INT_MAX_)) < 0);
  check((i & (~INT_MAX_ | 0)) < 0);
  check((i & (~INT_MAX_ & -1)) < 0);
  /* Other integer types. */
  check((l & ~LONG_MAX_) < 0);
  check((ll & ~LLONG_MAX_) < 0);
  /* Other uses of the value. */
  check((i & ~INT_MAX_) >> 1 < 0);
  check((i | ~INT_MAX_) / 2 < 0);
  check(!(i < ~INT_MAX_));
  check((long long)(i & ~INT_MAX_) < 0);
  check((double)(i & ~INT_MAX_) < 0);
  check((i ? i : ~INT_MAX_) < 0);
  check((i & e) < 0);
  check(global < 0 && is_min(global));
  /* An arithmetic operation with the same result. */
  check((i & (-INT_MAX_ - 1)) < 0);
}

int main(void) {
  test(-5, -5, -5);
  return fails;
}
