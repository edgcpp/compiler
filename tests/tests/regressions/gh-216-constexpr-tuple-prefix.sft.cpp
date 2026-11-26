//type: rp
//options: --c++26:--c++26 -tused
//remark:[GH #216] Constant evaluation of constexpr tuple prefixes.

namespace scalar_reference
{
  struct T {};
  constexpr T t{};
  constexpr int values[] = {11, 22}, others[] = {33, 44};
  int calls;

  template<decltype(sizeof(0)) I> constexpr const int& get(const T&)
  {
    if consteval { return values[I]; }
    else { ++calls; return others[I]; }
  }
}

namespace class_prvalue
{
  struct T {};
  constexpr T t{};
  int calls;

  struct X
  {
    int value;
    constexpr ~X() { value = 0; }
  };

  template<decltype(sizeof(0)) I> constexpr X get(const T&)
  {
    if consteval { return {I == 0 ? 11 : 22}; }
    else { ++calls; return {I == 0 ? 33 : 44}; }
  }
}

namespace std
{
  template<typename T> struct tuple_size;
  template<decltype(sizeof(0)) I, typename T> struct tuple_element;

  template<> struct tuple_size<const scalar_reference::T>
  {
    static constexpr decltype(sizeof(0)) value = 2;
  };
  template<decltype(sizeof(0)) I>
  struct tuple_element<I, const scalar_reference::T>
  {
    using type = const int;
  };

  template<> struct tuple_size<const class_prvalue::T>
  {
    static constexpr decltype(sizeof(0)) value = 2;
  };
  template<decltype(sizeof(0)) I>
  struct tuple_element<I, const class_prvalue::T>
  {
    using type = const class_prvalue::X;
  };
}

namespace scalar_reference
{
  bool f()
  {
    int sequence = 0;
    template for (constexpr int x : t) {
      static_assert(x == 11 || x == 22);
      sequence = sequence * 100 + x;
    }
    return sequence == 1122 && calls == 0;
  }
}

namespace class_prvalue
{
  constexpr int f()
  {
    int sequence = 0;
    /* A reference avoids introducing a second object with a destructor. */
    template for (constexpr const X& x : t) {
      static_assert(x.value == 11 || x.value == 22);
      sequence = sequence * 100 + x.value;
    }
    return sequence;
  }
  static_assert(f() == 1122);

  bool runtime_test()
  {
    return f() == 1122 && calls == 0;
  }
}

int main()
{
  return !scalar_reference::f() || !class_prvalue::runtime_test();
}
