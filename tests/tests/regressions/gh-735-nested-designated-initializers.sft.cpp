//type: fp
//options: --c++20:--c++20 --gnu_version 150200:--c++20 --clang_version 220100:--ms_c++20 --microsoft_version 1950
//remark: [GH #735] Nested designated initializers and direct-initialization designator braces.

namespace minimal {
  struct A { int x; };
  template<typename T> struct B { A a; T b; };
  template<typename T> auto f(T x) -> decltype(B<T>{{.x = 1}, x});
  using R = decltype(f(2));
}

namespace trailing_return_type {
  struct inner {
    const int *state;
    int data;
  };

  template<typename T> struct outer {
    inner member;
    T value;
  };

  template<typename T>
  constexpr auto make(T x)
      -> decltype(outer<T>{{.state = nullptr, .data = 1}, x}) {
    return outer<T>{{.state = nullptr, .data = 1}, x};
  }

  constexpr auto result = make(2);
  static_assert(result.member.state == nullptr);
  static_assert(result.member.data == 1);
  static_assert(result.value == 2);
}

namespace direct_init_designator {
  struct value {
    explicit constexpr value(int n) : n(n) {}
    int n;
  };

  struct inner { value member; };
  template<typename T> struct outer { inner member; };

  template<typename T>
  constexpr auto make(T x) -> decltype(outer<T>{{.member{x}}}) {
    return outer<T>{{.member{x}}};
  }

  static_assert(make(2).member.member.n == 2);
}

namespace direct_init_call_argument {
  struct value { explicit constexpr value(int) {} };
  struct arg { value x; };
  constexpr int f(arg, int n) { return n; }

  template<typename T>
  // The generated return type must preserve .x{n}, not .x = {n}.
  constexpr auto g(T n) -> decltype(f({.x{n}}, n)) {
    return f({.x{n}}, n);
  }

  static_assert(g(1) == 1);
}

namespace dependent_call {
  struct arg { int x, y; };
  constexpr int f(arg a, int n) { return a.x + a.y * n; }

  template<typename T>
  constexpr auto g(T n) -> decltype(f({.y = 2}, n)) {
    return f({.y = 2}, n);
  }

  static_assert(g(3) == 6);
}

namespace distinct_initialization_forms {
  struct value { explicit value(int); };
  template<typename T> struct inner { T member; };
  template<typename T> struct outer { inner<T> member; };

  // Only the direct-list overload can use value's explicit constructor.
  // GCC or Clang versions that merge these declarations may reject the call
  // below. EDG keeps them distinct in both emulation modes.
  template<typename T>
  auto f(int n) -> decltype(outer<T>{{.member = {n}}});
  template<typename T>
  auto f(int n) -> decltype(outer<T>{{.member{n}}});

  template<typename T, typename U> constexpr bool same = false;
  template<typename T> constexpr bool same<T, T> = true;
  static_assert(same<decltype(f<value>(1)), outer<value>>);
}

namespace reference_designator {
  int f();
  struct value { value(int, int); };
  struct aggregate { const value& ref; };

  aggregate implicit_temp{.ref{f(), 2}};
}
