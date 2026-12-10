//type:fp
//options:--c++17 --multi_trans_unit
//source_files:tu-2.C tu-3.C
//require:COMPILE_MULTIPLE_TRANSLATION_UNITS 1
//remark:Deduction guides that differ between translation units
// The guides in tu-3.C have the same parameters as the ones here, but
// different deduced types or a different explicit specifier.  The guides are
// not reachable from each other, so this is valid, but it gets a warning (for
// the nontemplate guides, it used to be an error that referred to the class
// template, or to the guide when only the explicit specifier differed).  Each
// translation unit uses its own guides.  tu-2.C has no guides, which must not
// end the search for the guides of the other translation units.  The guides
// with an array parameter differ in its bound, so they get no warning.
template<typename T> struct S { template<typename... U> S(U...); };
S(const char *) -> S<const char *>;
template<typename T> S(T, int) -> S<T>;
explicit S(int) -> S<int>;
template<typename T> explicit S(T, T, T) -> S<T>;
template<typename T> S(T a[sizeof(T)], int, int, int) -> S<T>;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<decltype(S("x")), S<const char *>>);
static_assert(same<decltype(S(1.0, 1)), S<double>>);
static_assert(same<decltype(S(1)), S<int>>);
static_assert(same<decltype(S('a', 'b', 'c')), S<char>>);
