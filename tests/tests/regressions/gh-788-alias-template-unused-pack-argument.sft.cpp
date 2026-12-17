//type:fp
//options:--c++11:--c++20 --clang --clang_version 180000:--c++20 --g++ --gnu_version 150200:--ms_c++20 --microsoft_version 1950

template<class> using Ignored = int;

template<class...> struct Impl;

template<> struct Impl<> {
  static constexpr unsigned size = 0;
};

template<class... Tail> struct Impl<int, Tail...> {
  static constexpr unsigned size = 1 + Impl<Tail...>::size;
};

template<class... Ts> constexpr unsigned count() {
  return Impl<Ignored<Ts>...>::size;
}

static_assert(count<>() == 0, "");
static_assert(count<char>() == 1, "");
static_assert(count<char, double>() == 2, "");

template<class... Ts> using Counted = Impl<Ignored<Ts>...>;

template<class... Ts>
constexpr auto count_through_alias() -> decltype(Counted<Ts...>::size) {
  return Counted<Ts...>::size;
}

static_assert(count_through_alias<>() == 0, "");
static_assert(count_through_alias<char, double>() == 2, "");

namespace alias_array_bound {
  template<class... Us> using A = int[sizeof...(Us) == 2 ? 1 : -1];
  template<class... Ts> using B = A<Ignored<Ts>...>;

  static_assert(sizeof(B<char, double>) == sizeof(int), "");
}

#if __cpp_concepts >= 201907L
namespace constrained_variable {
  template<class... Us> requires (sizeof...(Us) != 1)
  constexpr int v = 2;

  template<class... Ts> constexpr int f = v<Ignored<Ts>...>;

  static_assert(f<char, double> == 2, "");
}
#endif  /* __cpp_concepts >= 201907L */

namespace casts {
  template<class...> struct Count;
  template<class Head, class... Tail> struct Count<Head, Tail...> {
    static constexpr unsigned size = 1 + sizeof...(Tail);
  };

  template<class... Ts> constexpr unsigned count() {
    return Count<decltype((void *)(Ts*)0)...>::size;
  }

  static_assert(count<char, double>() == 2, "");
}
