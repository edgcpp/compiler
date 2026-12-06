//type:fp
//options:--c++11:--c++17:--c++20:--c++20 --g++ --gnu_version=150301:--ms_c++20 --microsoft_version 1950
//remark:Pack expansions of function types in explicit template arguments

// In the explicit template argument list of a function template, a function
// type followed by "..." (e.g., "f<W(Ts)...>()") was rejected ("type name is
// not allowed"): the disambiguation between a type-id and an expression
// accepted the type-id only when a comma or ">" followed it.  A functional
// cast followed by "..." (e.g., "f<int(Is)...>()") is an expression.  The
// template that is never used is diagnosed when function prototype
// instantiations are not deferred.

template <class A, class B> struct is_same {
  static const bool value = false;
};
template <class A> struct is_same<A, A> {
  static const bool value = true;
};
template <class... T> struct list {};
template <int... V> struct ints {};
struct W {};
struct A {};
template <class... T> constexpr list<T...> types() { return {}; }
template <int... V> constexpr ints<V...> values() { return {}; }
#if __cplusplus >= 201703L
template <auto F> struct holder { static const bool ok = true; };
#endif

template <class... P> constexpr bool t1() {
  return is_same<decltype(types<W(P)...>()), list<W(char), W(long)>>::value;
}
template <class... P> constexpr bool t2() {
  return is_same<decltype(types<W(A, P)..., int>()),
                 list<W(A, char), W(A, long), int>>::value;
}
template <class... P> constexpr bool t3() {
  return is_same<decltype(types<int(P)...>()),
                 list<int(char), int(long)>>::value;
}
template <class... P> constexpr bool t4() {
  return is_same<decltype(types<P(int)...>()),
                 list<char(int), long(int)>>::value;
}
#if __cplusplus >= 201703L
template <class... P> constexpr bool t5() {
  return holder<&types<W(P)...>>::ok;
}
#endif
template <int... I> constexpr bool t6() {
  return is_same<decltype(values<int(I)...>()), ints<1, 2, 3>>::value;
}
template <int... I> constexpr bool t7() {
  return is_same<decltype(values<long(I)..., 4>()), ints<1, 2, 3, 4>>::value;
}

static_assert(t1<char, long>(), "");
static_assert(t2<char, long>(), "");
static_assert(t3<char, long>(), "");
static_assert(t4<char, long>(), "");
#if __cplusplus >= 201703L
static_assert(t5<char, long>(), "");
#endif
static_assert(t6<1, 2, 3>(), "");
static_assert(t7<1, 2, 3>(), "");

template <class... P> constexpr int unused() {
  return sizeof(types<W(A, P)...>());
}
