//type:fp
//options_all:-tused
//options:--c++11 --gnu_version 150300:--c++20 --gnu_version 150300:--c++20 --clang_version 190100:--ms_c++20 --microsoft_version 1950
//remark:__builtin_addressof of a template-id or an overload set

// A template-id is resolved in every mode; in GCC and Microsoft modes, an
// overload set is resolved by the destination type.

template <class T> int f(T) { return 1; }
int h(int) { return 2; }
int h(double) { return 3; }
struct A {
  static int s(int) { return 4; }
  static int s(double) { return 5; }
};

// A template-id that designates a single specialization.
int (*p1)(int) = __builtin_addressof(f<int>);
constexpr int (*p2)(int) = __builtin_addressof(f<int>);
static_assert(p2 == &f<int>, "");
static_assert(__builtin_addressof(f<int>) == &f<int>, "");

void use(...);

#if TEST_NUMBER != 3
// GCC and Microsoft modes: overload sets, resolved by the destination type.
int (*p3)(int) = __builtin_addressof(h);
int (*p4)(double) = __builtin_addressof(A::s);
void take(int (*)(double));
template <class T> struct S { int (*p)(T) = __builtin_addressof(h); };

void g() {
  int (*p6)(double) =
      static_cast<int (*)(double)>(__builtin_addressof(h));
  int (*p7)(int);
  p7 = __builtin_addressof(h);
  take(__builtin_addressof(h));
  S<double> s;
  use(p6, p7, &s);
}

// In a function template, at instantiation.
template <class T> int (*k())(T) { return __builtin_addressof(h); }
template int (*k<int>())(int);
#endif

void g2() {
  auto p5 = __builtin_addressof(f<long>);
  bool b = __builtin_addressof(f<int>);
  if (__builtin_addressof(f<int>)) {
    use(p5, b);
  }
}

// A dependent template-id, resolved at instantiation.
template <class T> int (*dep())(T) { return __builtin_addressof(f<T>); }
int (*p8)(int) = dep<int>();
