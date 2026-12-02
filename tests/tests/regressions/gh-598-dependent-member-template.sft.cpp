//type:fp
//options:--c++11:--c++14:--c++20:--c++20 --gnu_version 150300:--c++20 --clang_version 190100:--ms_c++20 --microsoft_version 1950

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
struct Generic { template<class = void> int f() const; };
struct Overloaded { static int f(int); static int f(double); };
struct OverloadedGeneric {
  static int f(double);
  template<class = void> static int f(int);
};
struct Data { int f; };
struct StaticData { static int f; };

static_assert(!has_f<Plain>::value, "");
static_assert(!has_f<Overloaded>::value, "");
static_assert(!has_f<Data>::value, "");
static_assert(!has_f<StaticData>::value, "");
static_assert(has_f<Generic>::value, "");
static_assert(has_f<OverloadedGeneric>::value, "");
static_assert(!has_call_f<Overloaded>::value, "");
static_assert(has_call_f<OverloadedGeneric>::value, "");

#if __cpp_variable_templates >= 201304L
struct StaticGeneric { template<class = void> static int f; };
static_assert(has_f<StaticGeneric>::value, "");
#endif

#if __cpp_concepts >= 201907L
namespace N {
  struct S {};
  template<typename = void> int f(S);
}
int f();
template<typename T> auto g(T t) -> decltype(f<>(t));
static_assert(sizeof(g(N::S{})) == sizeof(int));

struct S { enum { E }; };
enum class ScopedEnum { E };
template<typename T> concept C = requires { T::template E<>; };
static_assert(!C<S>);
static_assert(!C<ScopedEnum>);
#endif
