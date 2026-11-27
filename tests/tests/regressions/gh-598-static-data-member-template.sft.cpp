//type:fp
//options:--c++14:--c++14 --gnu_version 150300:--c++14 --clang_version 190100:--ms_c++20 --microsoft_version 1950

template<class...> using void_t = void;
template<class T, class = void> struct has_f {
  static const bool value = false;
};
template<class T> struct has_f<T, void_t<decltype(&T::template f<>)>> {
  static const bool value = true;
};

struct Generic { template<class = void> int f() const; };
struct StaticGeneric { template<class = void> static int f; };
static_assert(has_f<Generic>::value, "");
static_assert(has_f<StaticGeneric>::value, "");
