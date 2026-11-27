//type:fp
//options:--c++20:--c++20 --gnu_version 150300:--c++20 --clang_version 190100:--ms_c++20 --microsoft_version 1950

namespace N {
  struct S {};
  template<typename = void> int f(S);
  template<typename = void> int h(S);
}
int f();
int h();
int h(int);
template<typename T> auto g(T t) -> decltype(f<>(t));
template<typename T> auto k(T t) -> decltype(h<>(t));
static_assert(sizeof(g(N::S{})) == sizeof(int));
static_assert(sizeof(k(N::S{})) == sizeof(int));
