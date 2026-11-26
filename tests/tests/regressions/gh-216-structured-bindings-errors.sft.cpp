//type: fn
//options: --c++26 --gnu_version 160000 -tused --no_warnings
//remark: [GH #216] Reject invalid structured binding component types.

using size_type = decltype(sizeof(0));

namespace std {
  template<typename T> struct tuple_size;
  template<size_type I, typename T> struct tuple_element;
}

namespace tuple_like_union {
  union U {
    int n;
    template<size_type> int get() const { return n; }
  };
}

template<> struct std::tuple_size<tuple_like_union::U> {
  static constexpr size_type value = 1;
};
template<> struct std::tuple_element<0, tuple_like_union::U> {
  using type = int;
};

namespace tuple_like_union {
  void f() {
    auto [x] = U{1};
  }
}

namespace array_of_unknown_bound {
  extern int a[];
  template<typename T> void f() {
    auto& [...x] = a;
  }
  template void f<int>();
}

namespace variable_length_array {
  template<typename T> void f(int n) {
    int a[n];
    auto& [...x] = a;
  }
  template void f<int>(int);
}
