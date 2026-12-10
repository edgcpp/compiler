//type:fp
//options:--c++17 --gnu_version=120300:--c++20 --gnu_version=150000
//require:USE_SOFTFLOAT 0
//remark:Constant evaluation of the log builtins
// GCC folds __builtin_log in constant expressions.  The front end computes
// the logarithm with the host's math library, which a softfloat
// configuration doesn't use, so there the calls are not folded.

constexpr float lg(float v) { return __builtin_logf(v); }

constexpr float l = __builtin_logf(5.f);
static_assert(l == 0x1.9c042p+0f, "");
static_assert(__builtin_logf(1.f) == 0, "");
static_assert(__builtin_logf(0.1f) == -0x1.26bb1cp+1f, "");
static_assert(__builtin_logf(0x1p-149f) == -0x1.9d1dap+6f, "");
static_assert(__builtin_logf(3.4e38f) == 0x1.62e356p+6f, "");
static_assert(lg(5.f) == l, "");

// As in GCC, calls to logf (e.g., declared by <math.h>) are folded like calls
// to the builtin.
extern "C" float logf(float);
static_assert(logf(5.f) == l, "");
