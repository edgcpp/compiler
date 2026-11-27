//type:fp
//options:--c++11:--c++11 --gnu_version 150300:--c++11 --clang_version 190100:--ms_c++20 --microsoft_version 1950

template<class...> using void_t = void;
template<class T, class = void> struct has_f {
  static const bool value = false;
};
template<class T> struct has_f<T, void_t<decltype(&T::template f<>)>> {
  static const bool value = true;
};

template<class T, class = void> struct has_call_f {
  static const bool value = false;
};
template<class T> struct has_call_f<T, void_t<decltype(T::template f<>(0))>> {
  static const bool value = true;
};

struct Plain { int f() const; };
struct Overloaded {
  int f() const;
  int f(int) const;
};
struct Generic { template<class = void> int f() const; };
struct OverloadedGeneric {
  int f(int) const;
  template<class = void> int f() const;
};
struct StaticOverloaded {
  static int f(int);
  static int f(double);
};
struct StaticOverloadedGeneric {
  static int f(double);
  template<class U> static int f(U);
};
struct Data { int f; };
struct StaticData { static int f; };
static_assert(!has_f<Plain>::value, "");
static_assert(!has_f<Overloaded>::value, "");
static_assert(!has_f<StaticOverloaded>::value, "");
static_assert(!has_f<Data>::value, "");
static_assert(!has_f<StaticData>::value, "");
static_assert(has_f<Generic>::value, "");
static_assert(has_f<OverloadedGeneric>::value, "");
static_assert(!has_call_f<StaticOverloaded>::value, "");
static_assert(has_call_f<StaticOverloadedGeneric>::value, "");
