//remark:Constant variables and bit-fields of dependent types [GH #734]
//type:fp
//options:--c++11:--c++11 --gnu_version 150200:--c++11 --clang_version 220100:--ms_c++20 --microsoft_version 1950

namespace template_template_parameter {
  template<template<typename> class TT> struct S {
    static const TT<int> value = 3;
    TT<unsigned> bits : value;
  };

  template<typename T> using Id = T;
  static_assert(S<Id>::value == 3, "");
  static_assert(S<Id>{7}.bits == 7, "");
}

namespace dependent_member_template {
  template<typename T> struct S {
    static const typename T::template Alias<int> value = 3;
    typename T::template Alias<unsigned> bits : value;
  };

  struct C {
    template<typename T> using Alias = T;
  };
  static_assert(S<C>::value == 3, "");
  static_assert(S<C>{7}.bits == 7, "");
}

namespace local_constant {
  template<template<typename> class TT> void f() {
    const TT<int> value = 3;
    [] { static_assert(value == 3, ""); }(); // GCC actually fails here
  }

  template<typename T> using Id = T;
  template void f<Id>();
}
