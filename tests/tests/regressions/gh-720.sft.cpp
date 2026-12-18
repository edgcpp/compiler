//type:fp
//options:--c++17 --gnu_version=120300:--c++20 --gnu_version=150000:--c++20 --clang --clang_version=210000:--c++20 --gnu_version=150000;fn
//remark:Constant evaluation of floor, log, and floating comparison builtins
// GCC folds __builtin_floor, __builtin_log, and the floating-point
// comparison builtins in constant expressions; Clang folds only the
// comparison builtins.  The cases in which __builtin_log is folded are in
// gh-720-log.

constexpr bool gt(float a, float b) { return __builtin_isgreater(a, b); }
constexpr bool un(double a, long double b) {
  return __builtin_isunordered(a, b);
}

enum E { e1 = 1, e2 = 2 };
constexpr bool ge(E a, double b) { return __builtin_isgreaterequal(a, b); }

#if TEST_NUMBER == 1 || TEST_NUMBER == 2
constexpr float fl(float v) { return __builtin_floorf(v); }

constexpr float f = __builtin_floorf(2.5f);
static_assert(f == 2, "");
static_assert(__builtin_floorf(-2.5f) == -3, "");
static_assert(__builtin_floorf(-0.5f) == -1, "");
static_assert(__builtin_floorf(0.5f) == 0 &&
              !__builtin_signbit(__builtin_floorf(0.5f)), "");
static_assert(__builtin_signbit(__builtin_floorf(-0.0f)), "");
static_assert(__builtin_floor(4503599627370495.5) == 4503599627370495.0, "");
static_assert(__builtin_floor(-1e300) == -1e300, "");
static_assert(__builtin_floorl(-2.5L) == -3, "");
static_assert(__builtin_floorf(__builtin_inff()) == __builtin_inff(), "");
static_assert(__builtin_isnan(__builtin_floorf(__builtin_nanf(""))), "");
static_assert(fl(-2.5f) == -3 && fl(2.5f) == 2, "");
static_assert(__builtin_floor(3.0) == 3 && __builtin_floor(-3.0) == -3, "");
static_assert(__builtin_floorf(0x1p-149f) == 0, "");
static_assert(__builtin_floorf(-0x1p-149f) == -1, "");
static_assert(__builtin_ceilf(0x1p-149f) == 1, "");
static_assert(__builtin_ceilf(-0.5f) == 0 &&
              __builtin_signbit(__builtin_ceilf(-0.5f)), "");
static_assert(__builtin_ceil(-2.5) == -2 && __builtin_ceil(2.5) == 3, "");
static_assert(__builtin_ceill(0.5L) == 1, "");

// As in GCC, calls to these library functions (e.g., declared by <math.h>) are
// folded like calls to the builtins.
extern "C" double floor(double);
extern "C" float floorf(float);
extern "C" long double floorl(long double);
extern "C" float ceilf(float);
extern "C" long double ceill(long double);
static_assert(floor(2.5) == 2 && floorf(-2.5f) == -3 && floorl(2.5L) == 2, "");
static_assert(ceilf(2.5f) == 3 && ceill(-2.5L) == -2, "");

// Values beyond the range of a 64-bit integer.
static_assert(__builtin_ceil(1e300) == 1e300, "");
static_assert(__builtin_ceil(-1e300) == -1e300, "");
static_assert(__builtin_ceil(9.3e18) == 9.3e18, "");
static_assert(__builtin_ceill(1e4000L) == 1e4000L, "");
static_assert(__builtin_ceil(4503599627370495.5) == 4503599627370496.0, "");
#endif

#if TEST_NUMBER <= 3
constexpr bool g = __builtin_isgreater(2.0f, 1.0f);
static_assert(g, "");
static_assert(!__builtin_isgreater(1.0f, 2.0f), "");
static_assert(!__builtin_isgreater(__builtin_nanf(""), 1.0f), "");
static_assert(__builtin_isgreater(2, 1.0), "");
// The int argument is converted to float (16777217 becomes 16777216).
static_assert(!__builtin_isgreater(16777217, 16777216.0f), "");
static_assert(__builtin_isgreaterequal(1.0, 1.0f), "");
static_assert(__builtin_isless(1.0, 2.0L), "");
static_assert(__builtin_islessequal(1.0, 1.0), "");
static_assert(__builtin_islessgreater(1.0, 2.0), "");
static_assert(!__builtin_islessgreater(1.0, 1.0), "");
static_assert(!__builtin_islessgreater(__builtin_nan(""), 1.0), "");
static_assert(__builtin_isunordered(__builtin_nan(""), 1.0), "");
static_assert(!__builtin_isunordered(1.0, 2.0), "");
constexpr float x = 1;
static_assert(__builtin_isgreater(x, 0.5f), "");
static_assert(gt(2, 1) && !gt(1, 2) && !gt(__builtin_nanf(""), 0), "");
static_assert(un(__builtin_nan(""), 0) && !un(0, 1), "");
#endif

#if TEST_NUMBER == 3
// Unlike GCC, Clang accepts an argument of unscoped enum type.
static_assert(__builtin_isgreater(e2, 1.0) && __builtin_isless(1.5f, e2), "");
static_assert(ge(e1, 1.0) && !ge(e1, 1.5), "");
#endif

#if TEST_NUMBER == 4
// GCC does not fold these either.
constexpr float b1 = __builtin_logf(0.f);
constexpr float b2 = __builtin_logf(-1.f);
constexpr float b3 = __builtin_logf(__builtin_inff());
constexpr bool b4 = __builtin_isgreater(2, 1);
constexpr bool b5 = __builtin_isgreater(e2, 1.0);
constexpr bool b6 = ge(e2, 1.0);
#endif
