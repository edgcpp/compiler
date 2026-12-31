//type:fp
//options:--c++20:--c++20 --g++ --gnu_version=150301:--ms_c++20 --microsoft_version 1950
//remark:No implicit typename in the type-id of a template argument

// In C++20, "typename" can be omitted before a qualified name in some
// parameter declarations, but not in a function type used as a template
// argument.  So "W(int(), Ts::value)" in a template argument list is a
// functional cast (an expression), not the type of a function with a
// parameter of type "Ts::value".  The disambiguation between a type-id and
// an expression nevertheless implied "typename" there, so g1 and g2 below
// were rejected.

struct W {
  int a, b;
  constexpr W(int x, int y) : a(x), b(y) {}
};
template <class... Ts> constexpr int f() { return 1; }
template <W... Ws> constexpr int f() { return 2; }

struct A {
  static constexpr int value = 1;
  using type = int;
};

template <class T> constexpr int g1() { return f<W(int(), T::value)>(); }
template <class... Ts> constexpr int g2() {
  return f<W(int(), Ts::value)...>();
}
template <class... Ts> constexpr int g3() {
  return f<W(int(), typename Ts::type)...>();
}

static_assert(g1<A>() == 2, "");
static_assert(g2<A>() == 2, "");
static_assert(g2<A, A>() == 2, "");
static_assert(g3<A>() == 1, "");
