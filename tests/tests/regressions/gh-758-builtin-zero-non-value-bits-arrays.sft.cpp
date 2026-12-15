//type:cp
//options:--ms_c++17 --microsoft_version 1950
//remark:Clearing padding on arrays of scalars or unions must not crash.

namespace multidimensional_scalar_array {

  void f() {
    int a[2][2] = {};
    __builtin_zero_non_value_bits(a);
    __builtin_zero_non_value_bits(&a);
  }

}

namespace pointer_to_scalar_array {

  void f() {
    int a[2] = {};
    __builtin_zero_non_value_bits(&a);
  }

}

namespace union_array {

  union U {
    char c;
    int i;
  };

  void f() {
    U a[2] = {};
    __builtin_zero_non_value_bits(&a);
  }

}

namespace struct_with_array_member {

  union U {
    char c;
    int i;
  };

  struct S {
    char c;
    int a[2];
    U u[2];
  };

  void f(S* p) {
    __builtin_zero_non_value_bits(p);
  }

}
