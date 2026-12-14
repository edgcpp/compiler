//remark:Invalid static member and bit-field types [GH #734]
//type:fn
//options:--c++11:--c++11 --gnu_version 150200:--c++11 --clang_version 220100:--ms_c++20 --microsoft_version 1950:--c++11 --gnu_version 150200 --diag_warning=invalid_member_constant_type

namespace invalid_static_member_type {
  template<template<typename> class TT> struct S {
    static const TT<int> value = 0;
  };

  template<typename> struct C { C(int); };
  template struct S<C>;  /* Error: non-literal class with an initializer. */
}

namespace invalid_bit_field_type {
  template<typename T> struct S {
    typename T::template Alias<int> bits : 3;
  };

  struct C {
    template<typename> using Alias = float;
  };
  template struct S<C>;  /* Error: bit-field of floating-point type. */
}

namespace known_class_type {
  template<typename> struct C {};

  /* C<T> is a class type even though it depends on T.  Diagnose both
     declarations without instantiating S (although not everyone does diagnose
     these cases). */
  template<typename T> struct S {
    static const C<T> value = 0;
    C<T> bits : 3;
  };
}

namespace nonliteral_class_type {
  struct X { X(int); };

  template<typename T> struct S {
    static const T value = 0;
  };
  S<X> s;
}

namespace literal_class_type {
  struct L {
    int i;
    constexpr L(int n) : i(n) {}
  };

  template<typename T> struct S {
    static const T value = 0;
  };
  S<L> s;
}
