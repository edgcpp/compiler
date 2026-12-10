//type:fp
//options_all:--c++17 -A -tused
//remark:[GH #661] A tuple_size without "value" selects the data members.

namespace std {
  template <typename T> struct tuple_size;
}

/* std::tuple_size<S> is complete but has no member "value", so the
   bindings name the data members of S. */
struct S { int a, b; };
template <> struct std::tuple_size<S> {};

void f() {
  auto [x, y] = S{1, 2};
  (void)x; (void)y;
}

/* The same holds for a partial specialization, as the standard library
   provides for std::tuple_size<const T>. */
struct P { int a, b; };
template <typename T> struct std::tuple_size<const T> {};

void g() {
  const auto [x, y] = P{1, 2};
  (void)x; (void)y;
}

//cwg: 2386
//title: tuple_size requirements for structured binding
//meeting: Kona 02/19
//edg_status: GH #661
//fixed_in: 7.1
