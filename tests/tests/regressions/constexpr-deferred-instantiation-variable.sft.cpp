//type:fp
//options:--g++ --gnu_version 150200 --c++20:--clang_version 220100 --c++20:--ms_c++20 --microsoft_version 1950
//remark:Defer instantiations while a variable template instance is instantiated.

template <class T> struct A {};
template <class T> constexpr int v = sizeof(A<T>);
template <class T> struct B {
  constexpr ~B() { static_assert(v<T>); }
};
struct S {
  void g(B<int> = {}) { (void)v<int>; }
};
