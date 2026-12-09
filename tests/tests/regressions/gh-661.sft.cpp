//type:rp
//options:--c++17:--c++20:--c++26:--c++17 --g++ --gnu_version=150000:--c++20 --clang_version 230100:--ms_c++20 --microsoft_version 1950
// A structured binding uses the tuple-like protocol only if
// std::tuple_size<E> is a complete class type with a member named "value"
// (Core issue 2386).  A complete specialization without such a member
// selects the data-member case instead.  Previously the front end reported
// that std::tuple_size<E>::value was not a valid integral constant
// expression.  Each failing check prints its line number.
extern "C" int printf(const char *, ...);
int fails;
void check_(bool b, int line) {
  if (!b) {
    printf("check on line %d failed\n", line);
    ++fails;
  }
}
#define check(b) check_(b, __LINE__)

namespace std {
  using size_t = decltype(sizeof(0));
  template <typename T> struct tuple_size;
  template <size_t I, typename T> struct tuple_element;
}

// A complete specialization without "value".
struct S { int n; };
template <> struct std::tuple_size<S> {};

// The standard library defines std::tuple_size<const T> for every T, and
// gives it no member "value" when T is not tuple-like ([tuple.helper]).
// Binding a const object of a plain struct must still use its members.
struct P { int a, b; };
template <typename T> struct std::tuple_size<const T> {};

// "value" inherited from a base is a member named "value": the tuple-like
// protocol is used, and x binds to get<0>(), not to the data member.
struct T { int m; template <std::size_t> int get() const { return 42; } };
struct one { static const std::size_t value = 1; };
template <> struct std::tuple_size<T> : one {};
template <> struct std::tuple_element<0, T> { using type = int; };

template <typename U> int first(U u) {
  auto [x] = u;
  return x;
}

int main() {
  {
    auto [x] = S{1};
    check(x == 1);
  }
  {
    const auto [x, y] = P{2, 3};
    check(x == 2 && y == 3);
  }
  {
    auto [x] = T{7};
    check(x == 42);
  }
  check(first(S{4}) == 4);
  check(first(T{5}) == 42);
#if __cplusplus > 202302L
  {
    int sum = 0;
    template for (auto v : S{6}) {
      sum += v;
    }
    check(sum == 6);
  }
#endif
  return fails;
}
