template<typename T> struct S { template<typename... U> S(U...); };
S(const char *) -> S<int>;
template<typename U> S(U, int) -> S<U *>;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<decltype(S("x")), S<int>>);
static_assert(same<decltype(S(1.0, 1)), S<double *>>);
