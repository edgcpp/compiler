//type: fn
//options: --c++26
//remark:[GH #216] Member and ADL bounds select the iterating form.

namespace enum_bounds
{
  enum E { e };

  constexpr int values[] = {1};
  constexpr const int* begin(E) { return values; }
  constexpr const int* end(E) { return values + 1; }

  void f()
  {
    template for (constexpr auto x : e) { (void)x; }
  }
}

namespace pointer_bounds
{
  struct X { };

  X values[1];
  constexpr X* begin(X *p) { return p; }
  constexpr X* end(X *p) { return p + 1; }

  void f()
  {
    static constexpr X *p = values;
    template for (constexpr auto &x : p) { (void)x; }
  }
}

namespace lvalue_only_bounds
{
  struct S { int value; };

  constexpr const int* begin(S& s) { return &s.value; }
  constexpr const int* end(S& s) { return &s.value + 1; }

  void f()
  {
    template for (auto x : S{1}) { (void)x; }
  }

  void g()
  {
    static S s{1};
    template for (auto x : static_cast<S&&>(s)) { (void)x; }
  }
}

namespace member_bounds
{
  struct S
  {
    int value;
    constexpr const int* begin() const { return &value; }
    constexpr const int* end() const { return &value + 1; }
  };

  void f()
  {
    static constexpr S s{1};
    template for (auto x : s) { (void)x; }
  }
}

namespace uninstantiated_member_bounds
{
  template<typename T> struct S
  {
    T value;
    constexpr const T* begin() const { return &value; }
    constexpr const T* end() const { return &value + 1; }
  };

  /* Finding the members must instantiate S<int>; the extern declaration
     does not already require a complete type. */
  extern const S<int> s;

  void f()
  {
    template for (auto x : s) { (void)x; }
  }

  constexpr S<int> s{1};
}
