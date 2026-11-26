//type: rp
//options: --c++26:--c++26 -tused
//remark:[GH #216] Lifetimes of temporaries in expansion statements.

namespace initializer_temporaries
{
  struct S
  {
    int& live;
    constexpr S(int& n) : live(n) { ++live; }
    constexpr ~S() { --live; }
    constexpr int get() const { return live; }
  };

  constexpr const S& identity(const S& s) { return s; }

  bool f()
  {
    int live = 0;
    /* [class.temporary]/8 extends S even though the iterator is an int.
       Each element's temporary dies before the next element starts. */
    template for (int x : { S(live).get(), S(live).get() })
    {
      if (live != 1 || x != 1) return false;
    }
    return live == 0;
  }
}

namespace indirect_reference
{
  using initializer_temporaries::S;
  using initializer_temporaries::identity;

  constexpr bool f()
  {
    int live = 0;
    /* A call returning a reference does not ordinarily extend its argument
       temporary's lifetime; the expansion-specific rule does. */
    template for (const auto& x : { identity(S(live)), identity(S(live)) })
    {
      if (live != 1 || x.get() != 1) return false;
    }
    return live == 0;
  }
  static_assert(f());
}

namespace instantiated_initializer
{
  template<typename T> bool f()
  {
    int live = 0;
    template for (auto x : { T(live).get(), T(live).get() })
    {
      if (live != 1 || x != 1) return false;
    }
    template for (auto&& x : { T(live), T(live) })
    {
      if (live != 1 || x.get() != 1) return false;
    }
    return live == 0;
  }
}

namespace destructuring_initializer_temporaries
{
  using initializer_temporaries::S;

  struct W { S s; };

  constexpr bool f()
  {
    int live = 0, visits = 0;
    template for (const auto& x : W{S(live)})
    {
      if (live != 1 || x.get() != 1) return false;
      ++visits;
    }
    return live == 0 && visits == 1;
  }
  static_assert(f());
}

namespace tuple_binding_lifetimes
{
  struct X
  {
    int& destroyed;
    int id;
    constexpr ~X() { destroyed = 10 * destroyed + id; }
  };

  struct T { int& destroyed; };

  template<unsigned long I> constexpr X get(const T& t)
  {
    return {t.destroyed, I == 0 ? 1 : 2};
  }
}

namespace std
{
  template<typename T> struct tuple_size;
  template<unsigned long I, typename T> struct tuple_element;
  template<> struct tuple_size<tuple_binding_lifetimes::T>
  {
    static constexpr unsigned long value = 2;
  };
  template<unsigned long I> struct tuple_element<I, tuple_binding_lifetimes::T>
  {
    using type = tuple_binding_lifetimes::X;
  };
}

namespace tuple_binding_lifetimes
{
  constexpr int f(bool stop)
  {
    int destroyed = 0;
    bool copies_destroyed_in_order = true;
    T t{destroyed};
    template for (auto x : t)
    {
      /* Only the previous element's copy can have been destroyed here. */
      copies_destroyed_in_order &= destroyed == (x.id == 1 ? 0 : 3);
      x.id += 2;
      if (stop) break;
    }
    /* Element copies die at the end of each element block; the get results
       die in reverse order when the expansion scope is exited. */
    return copies_destroyed_in_order ? destroyed : -1;
  }
  static_assert(f(false) == 3421);
  static_assert(f(true) == 321);
}

namespace tuple_get_temporaries
{
  struct T { int trace = 0; };

  struct Guard
  {
    T* t = nullptr;
    int id = 0;
    constexpr ~Guard() { if (t) t->trace = 10 * t->trace + id; }
  };

  template<unsigned long I> constexpr int get(T& t, Guard&& g = {})
  {
    g.t = &t;
    g.id = I + 1;
    return t.trace;
  }

  struct U { const int* p = nullptr; };

  template<unsigned long I> constexpr int get(U& u, const int& n = 3)
  {
    if constexpr (I == 0) {
      u.p = &n;
      return 0;
    } else {
      return *u.p;
    }
  }
}

namespace tuple_prvalue_binding
{
  struct T {};
  struct B { constexpr virtual int value() const { return 1; } };
  struct D : B { constexpr int value() const override { return 2; } };

  template<unsigned long I> constexpr D get(T&) { return {}; }
}

namespace std
{
  template<> struct tuple_size<tuple_get_temporaries::T>
  {
    static constexpr unsigned long value = 2;
  };
  template<unsigned long I> struct tuple_element<I, tuple_get_temporaries::T>
  {
    using type = int;
  };
  template<> struct tuple_size<tuple_get_temporaries::U>
  {
    static constexpr unsigned long value = 2;
  };
  template<unsigned long I> struct tuple_element<I, tuple_get_temporaries::U>
  {
    using type = int;
  };
  template<> struct tuple_size<tuple_prvalue_binding::T>
  {
    static constexpr unsigned long value = 1;
  };
  template<> struct tuple_element<0, tuple_prvalue_binding::T>
  {
    using type = tuple_prvalue_binding::B;
  };
}

namespace tuple_get_temporaries
{
  constexpr bool f()
  {
    T t;
    bool ok = true;
    template for (auto x : t) {
      ok &= x == 0 && t.trace == 21;
    }
    return ok;
  }
  static_assert(f());

  constexpr int g()
  {
    U u;
    int sum = 0;
    template for (auto x : u) { sum += x; }
    return sum;
  }
  static_assert(g() == 3);
}

namespace tuple_prvalue_binding
{
  constexpr int f()
  {
    T t;
    int result = 0;
    template for (auto& x : t) { result += x.value(); }
    return result;
  }
  static_assert(f() == 1);
}

namespace folded_element_destructor
{
  struct T
  {
    int value;
    constexpr ~T() {}
  };

  int destroyed;
  struct W
  {
    int value;
    constexpr W(int x, const T& t = T{1}) : value(x + t.value) {}
    constexpr ~W()
    {
      if (!__builtin_is_constant_evaluated())
        destroyed = 10 * destroyed + value;
    }
  };

  struct S { int a; int b; };
  constexpr S s{1, 2};

  bool f()
  {
    int result = 0;
    template for (constexpr W w : s) { result += w.value; }
    return result == 5 && destroyed == 23;
  }
}

int main()
{
  return !folded_element_destructor::f() || !initializer_temporaries::f() ||
         !indirect_reference::f() ||
         !instantiated_initializer::f<initializer_temporaries::S>() ||
         !destructuring_initializer_temporaries::f() ||
         tuple_binding_lifetimes::f(false) != 3421 ||
         tuple_binding_lifetimes::f(true) != 321 ||
         !tuple_get_temporaries::f() || tuple_get_temporaries::g() != 3 ||
         tuple_prvalue_binding::f() != 1;
}
