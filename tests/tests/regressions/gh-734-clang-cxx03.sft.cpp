//remark:Dependent static member initializer in Clang C++03 mode [GH #734]
//type:fp
//options:--c++03 --clang_version 220100

namespace alias_template_extension {
  template<template<typename> class TT> struct S {
    static const TT<int> value = 3;
    unsigned bits : value;
  };

  template<typename T> using Id = T;
  S<Id> s;
  typedef char Check[S<Id>::value == 3 ? 1 : -1];
}
