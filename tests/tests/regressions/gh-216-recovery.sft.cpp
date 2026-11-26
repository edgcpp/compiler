//type: fn
//options: --c++26
//remark:[GH #216] Stop expansion after a failed binding.

namespace tuple_binding {
  struct S { int value; };

  template<decltype(sizeof(0)) I>
  int&& get(S& s) { return static_cast<int&&>(s.value); }
}

namespace std {
  template<typename T> struct tuple_size;
  template<decltype(sizeof(0)) I, typename T> struct tuple_element;

  template<> struct tuple_size<tuple_binding::S> {
    static constexpr decltype(sizeof(0)) value = 2;
  };
  template<> struct tuple_element<0, tuple_binding::S> { using type = int&; };
  /* The second component must not be instantiated after the first fails. */
}

namespace tuple_binding {
  void f(S& s) {
    template for (auto& x : s) { (void)x; }
  }
}

namespace enumerating_reachability {
  int f(int n) {
    template for (constexpr int x : {1, n, 3}) { return x; }
    return 4;  /* No spurious unreachable-statement warning. */
  }
}

namespace destructuring_reachability {
  struct X {
    int value;
    constexpr X(int n) : value(n) { if (n == 2) throw 0; }
  };

  int f() {
    constexpr int a[] = {1, 2, 3};
    template for (constexpr X x : a) { return x.value; }
    return 4;  /* No spurious unreachable-statement warning. */
  }
}
