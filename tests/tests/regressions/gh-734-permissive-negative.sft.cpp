//remark:Invalid static member initializers in GNU permissive mode [GH #734]
//type:fn
//options:--c++14 --gnu_version 150200 --diag_warning=invalid_member_constant_type

namespace member_variable_template {
  struct L {
    int i;
    constexpr L(int n) : i(n) {}
  };

  int f();

  struct M {
    // error at template definition time with EDG, gcc with -fpermissive only
    // errors at template instantiation (and would accept it with an
    // out-of-class definition)
    template<typename T> static const L value = f();
  };

  int i = M::value<int>.i;
}

namespace unknown_array_bound {
  struct S {
    static const char text[] = "abc";
  };
}
