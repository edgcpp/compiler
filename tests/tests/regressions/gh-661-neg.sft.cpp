//type:fn
//options:--c++17:--c++26
// When std::tuple_size<E> has a member named "value", the tuple-like
// protocol is selected (Core issue 2386), so "value" must be a valid integral
// constant expression.  Each of these bindings is an error.

namespace std {
  using size_t = decltype(sizeof(0));
  template <typename T> struct tuple_size;
}

struct A { int n; };
struct B { int n; };
struct C { int n; };
int v;
template <> struct std::tuple_size<A> { static int value; };
template <> struct std::tuple_size<B> { static int value(); };
template <> struct std::tuple_size<C> { static constexpr int &value = v; };

void f() {
  auto [a] = A{1};                         // Error.
  auto [b] = B{1};                         // Error.
  auto [c] = C{1};                         // Error.
}
