//type:fp
//options:--c++17 --multi_trans_unit
//source_files:tu-2.C
//remark:Deduction guides deducing different types in translation units
// The guides in tu-2.C have the same parameters as the ones here, but
// different deduced types.  The guides are not reachable from each other,
// so this is valid, but it gets a warning (for the nontemplate guide, it
// used to be an error that referred to the class template).  Each
// translation unit uses its own guides.
template<typename T> struct S { template<typename... U> S(U...); };
S(const char *) -> S<const char *>;
template<typename T> S(T, int) -> S<T>;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<decltype(S("x")), S<const char *>>);
static_assert(same<decltype(S(1.0, 1)), S<double>>);
