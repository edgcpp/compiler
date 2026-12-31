//type:rp
//options_all:--c++20 --g++ --gnu_version=150000
//remark:<=> on _Float32x and _Float64x operands, including NaNs
// Lowering <=> on these types (which have the formats of double and long
// double) used to fail an assertion when the NaN test was made.

#include <compare>

_Float32x nan32x() { return __builtin_nan(""); }
_Float64x nan64x() { return __builtin_nanl(""); }

template<class T> int check(T one, T two, T nan) {
  int failures = 0;
  if ((one <=> two) != std::partial_ordering::less) failures |= 1;
  if ((two <=> one) != std::partial_ordering::greater) failures |= 2;
  if ((one <=> one) != std::partial_ordering::equivalent) failures |= 4;
  if ((one <=> nan) != std::partial_ordering::unordered) failures |= 8;
  if ((nan <=> one) != std::partial_ordering::unordered) failures |= 16;
  return failures;
}

auto f32x(_Float32x a, _Float32x b) { return a <=> b; }
auto f64x(_Float64x a, _Float64x b) { return a <=> b; }

int main() {
  int failures = check<_Float32x>(1, 2, nan32x());
  failures |= check<_Float64x>(1, 2, nan64x()) << 5;
  if (f32x(1, nan32x()) != std::partial_ordering::unordered) failures |= 1024;
  if (f64x(nan64x(), 1) != std::partial_ordering::unordered) failures |= 2048;
  return failures != 0;
}
