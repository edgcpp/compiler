//type: fn
//options: --c++26
//remark:[GH #216] Constexpr expansion elements require constant destruction.

namespace non_constant_destruction {
  struct D {
    mutable int m;
    constexpr D(int n) : m(n) {}
    constexpr ~D() { if (m != 1) throw 0; }
  };

  struct S { int n; };
  constexpr S s{1};

  void f() {
    template for (constexpr D x : s) { (void)x; }
  }
}
