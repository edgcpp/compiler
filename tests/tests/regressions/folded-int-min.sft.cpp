//type:rp
//options:--c++17:--c++20 --g++:--c++20 --clang:--ms_c++20
// See folded-int-min-c.sft.c: The most negative value of a signed type must
// keep its type if it is the result of a folded bitwise operation.
constexpr int int_max = (int)(~0U >> 1);
constexpr int int_min = ~int_max;

template<int N> bool negative(int i) { return (i & N) < 0; }
template<class T> bool negative_mask(T t) {
  return (t & ~(T)(~0ULL >> (65 - 8 * sizeof(T)))) < 0;
}
bool default_arg(int i, int mask = ~int_max) { return (i & mask) < 0; }

int main() {
  int  fails = 0;
  int  i = -5;
  auto lambda = [](int j) { return (j & int_min) < 0; };

  if (!negative<~int_max>(i)) fails |= 1;
  if (!negative<int_min>(i)) fails |= 2;
  if (!negative_mask(i)) fails |= 4;
  if (!negative_mask(-5L)) fails |= 8;
  if (!negative_mask(-5LL)) fails |= 16;
  if (!default_arg(i)) fails |= 32;
  if (!lambda(i)) fails |= 64;
  return fails;
}
