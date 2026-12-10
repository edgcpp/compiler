template<typename T, typename U> constexpr bool same = false;
template<typename T> constexpr bool same<T, T> = true;

template<typename T> struct S { S(T); };
template<typename T> S(T) -> S<T>;
S(const char *) -> S<const char *>;

namespace N {
  template<typename T> struct P { P(T); };
  template<typename T> P(T) -> P<T>;
}

template<typename T> struct F { F(T); F(T, T); };
template<typename T> F(T) -> F<T>;
template<typename T> F(T, T) -> F<T>;

#if __cplusplus > 201703L
template<typename T> concept Wide = sizeof(T) > 1;
namespace N {
  template<typename T> struct C { C(T); };
  template<Wide T> C(T) -> C<T>;
  template<typename T> requires (!Wide<T>) C(T) -> C<int>;
}
#endif
