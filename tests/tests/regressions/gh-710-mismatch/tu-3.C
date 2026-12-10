template<typename T> struct S { template<typename... U> S(U...); };
S(const char *) -> S<int>;
template<typename U> S(U, int) -> S<U *>;
S(int) -> S<int>;
template<typename T> S(T, T, T) -> S<T>;
template<typename T> S(T a[sizeof(T) + 1], int, int, int) -> S<T>;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<decltype(S("x")), S<int>>);
static_assert(same<decltype(S(1.0, 1)), S<double *>>);
// Copy-initialization uses the guides, which are not explicit here.
S s1 = 1;
S s3 = {'a', 'b', 'c'};
static_assert(same<decltype(s1), S<int>>);
static_assert(same<decltype(s3), S<char>>);
