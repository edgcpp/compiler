//remark:Hard error for a GNU C++03 static member initializer [GH #734]
//type:fn
//options:--c++03 --gnu_version 150200 --diag_warning=invalid_member_constant_type

namespace literal_class_type {
  template<typename> struct L {};

  template<typename T> struct S {
    static const T value = T();
  };
  S<L<int> > s;
}
