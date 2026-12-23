//type:fp
//options:--c++17:--c++20
//remark:Tuple-like range-for bindings after a recursive constexpr call
// The bindings of a tuple-like structured binding declaration in a
// range-based for-statement were mapped to new storage in each iteration of
// a constant evaluation but never unmapped.  After a recursive call that ran
// the same loop returned, the bindings of the outer call still referred to
// the inner call's released storage ("access to uninitialized object").
namespace std {
  using size_t = decltype(sizeof 0);
  template<class T> struct tuple_size;
  template<size_t I, class T> struct tuple_element;
}
struct P {
  int a, b;
  template<std::size_t I> constexpr int get() const { return I == 0 ? a : b; }
};
template<> struct std::tuple_size<P> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, P> { using type = int; };

constexpr int clobber(int n) {
  int junk[8] = {};
  for (int i = 0; i < 8; ++i) junk[i] = n;
  return junk[7] - n;
}

constexpr int sum_pairs(int depth) {
  P arr[2] = {{depth, depth * 10}, {depth + 1, depth + 2}};
  int sum = 0;
  for (auto [x, y] : arr) {
    if (depth > 0) sum += sum_pairs(depth - 1) + clobber(depth);
    sum += x + y;
  }
  return sum;
}
static_assert(sum_pairs(0) == 3, "");
static_assert(sum_pairs(1) == 22, "");
static_assert(sum_pairs(2) == 73, "");

constexpr int two_loops() {
  P arr[3] = {{1, 2}, {3, 4}, {5, 6}};
  int sum = 0;
  for (auto [x, y] : arr) sum += x * y;
  for (auto [x, y] : arr) sum += x;
  return sum;
}
static_assert(two_loops() == 2 + 12 + 30 + 9, "");
