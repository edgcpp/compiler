//type: fn
//options: --c++26 --no_warnings
//remark:[GH #216] Constant evaluation of unused constexpr tuple bindings.

namespace non_constexpr_get
{
  struct T {};
  constexpr T t{};

  template<decltype(sizeof(0)) I> int get(const T&) { return 1; }
}

namespace non_constant_destruction
{
  void fail();

  struct X
  {
    int value;
    constexpr ~X() { if (value != 0) fail(); }
  };

  struct T { int value; };
  constexpr T t{1};

  template<decltype(sizeof(0)) I> constexpr X get(const T& t)
  {
    return {t.value};
  }
}

namespace std
{
  template<typename T> struct tuple_size;
  template<decltype(sizeof(0)) I, typename T> struct tuple_element;

  template<> struct tuple_size<const non_constexpr_get::T>
  {
    static constexpr decltype(sizeof(0)) value = 1;
  };
  template<> struct tuple_element<0, const non_constexpr_get::T>
  {
    using type = const int;
  };

  template<> struct tuple_size<const non_constant_destruction::T>
  {
    static constexpr decltype(sizeof(0)) value = 1;
  };
  template<> struct tuple_element<0, const non_constant_destruction::T>
  {
    using type = const non_constant_destruction::X;
  };
}

namespace non_constexpr_get
{
  void f()
  {
    template for (constexpr int x : t) {}
  }
}

namespace non_constant_destruction
{
  void f()
  {
    /* A reference leaves the hidden tuple binding as the only X object. */
    template for (constexpr const X& x : t) {}
  }
}
