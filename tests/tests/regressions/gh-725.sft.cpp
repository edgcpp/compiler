//type:fp
//options:--c++11:--gn 150200:--clang_version 220100:--ms_c++20 --microsoft_version 1950
//remark:Preserve parentheses around temporary non-type template arguments

/* This test previously failed only with PARENS_IN_IL set to FALSE. */
namespace value_init_pack {
  template<typename... T> constexpr int f() { return 1; }
  template<int... N> constexpr int f() { return 2; }

  template<typename... T> constexpr int g() { return f<(T())...>(); }
  template<typename... T> constexpr int h() { return f<T()...>(); }

  static_assert(g<int, long>() == 2, "must select the value overload");
  static_assert(h<int, long>() == 1, "must select the type overload");
}

namespace value_init_single {
  template<typename T> constexpr int f() { return 1; }
  template<int N> constexpr int f() { return 2; }

  template<typename T> constexpr int g() { return f<(T())>(); }
  template<typename T> constexpr int h() { return f<T()>(); }

  static_assert(g<int>() == 2, "must select the value overload");
  static_assert(h<int>() == 1, "must select the type overload");
}

namespace ctor_init_disambig {
  struct S {
    constexpr S(int, int) {}
    constexpr operator int() const { return 0; }
  };

  template<typename T> constexpr int f() { return 1; }
  template<int N> constexpr int f() { return 2; }

  template<typename T, typename U, typename V>
  constexpr int g() { return f<(T(U(), V()))>(); }
  template<typename T, typename U, typename V>
  constexpr int h() { return f<T(U(), V())>(); }

  static_assert(g<S, int, long>() == 2, "must select the value overload");
  static_assert(h<S, int, long>() == 1, "must select the type overload");
}

namespace nondependent_constant {
  struct S {
    constexpr S() {}
    constexpr operator int() const { return 3; }
  };

  template<typename T> constexpr int f() { return 1; }
  template<int N> constexpr int f() { return N; }

  static_assert(f<2>() == 2, "plain constant template argument");
  static_assert(f<(S())>() == 3, "must select the value overload");
  static_assert(f<(S())>() == 3, "second use with suppressed backing expr");
  static_assert(f<S()>() == 1, "must select the type overload");
}
