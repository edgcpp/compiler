//remark:Dependent constexpr member variable templates [GH #734]
//type:fp
//options:--c++14:--c++14 --gnu_version 150200:--c++14 --clang_version 220100:--ms_c++20 --microsoft_version 1950

namespace constexpr_constructor {
  template<typename> struct C {
    int value;
    constexpr C(int n) : value(n) {}
  };

  template<template<typename> class TT> struct S {
    template<typename> static constexpr TT<int> member = 3;
  };

  static_assert(S<C>::member<int>.value == 3, "");
}

namespace dependent_class_type {
  template<typename> struct C {
    int value;
    constexpr C(int n) : value(n) {}
  };

  template<typename T> struct S {
    template<typename> static constexpr C<T> member = 3;
  };

  static_assert(S<int>::member<int>.value == 3, "");
}
