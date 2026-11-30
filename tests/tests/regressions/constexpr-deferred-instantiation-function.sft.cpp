//type:fp
//options:--g++ --gnu_version 150200 --c++20:--clang_version 220100 --c++20:--ms_c++20 --microsoft_version 1950
//remark:Defer instantiations while a constexpr function template instance is instantiated.

template <class T> struct A {};
template <class T> constexpr int f() { return sizeof(A<T>); }
template <class T> struct B {
  constexpr ~B() { static_assert(f<T>()); }
};
struct S {
  void g(B<int> = {}) { f<int>(); }
};
