//type:fn
//options:--c++20 --gnu_version 150300:--c++20 --clang_version 190100:--ms_c++20 --microsoft_version 1950:--c++11 --microsoft --microsoft_version 1310
//remark:__builtin_addressof of an unresolved overload set or of a nonstatic
//remark:member function name: diagnostics, not an internal error.  In clang
//remark:mode, an overload set is an error even with a destination type.

int h(int);
int h(double);
struct A {
  static int s(int);
  static int s(double);
  void m(int);
  void n(int);
  void n(double);
  template <class T> void t(T);
  void k() { auto pm = __builtin_addressof(m); }
};

void g() {
  (void)__builtin_addressof(h);
  auto q = __builtin_addressof(h);
}

// Like std::addressof, a member function name does not give a pointer to
// member, also in Microsoft modes before 1400, which accept "A::m" for
// "&A::m".
void g3() {
  void (A::*pm1)(int) = __builtin_addressof(A::m);
  void (A::*pm2)(int) = __builtin_addressof(A::n);
  void (A::*pm3)(int) = __builtin_addressof(A::t<int>);
}

template <class T> void (T::*hm())(int) { return __builtin_addressof(T::m); }
template void (A::*hm<A>())(int);

#if TEST_NUMBER == 2
// In clang mode, like std::addressof, an overload set is not resolved by
// the destination type.
int (*p1)(int) = __builtin_addressof(h);
int (*p2)(double) = __builtin_addressof(A::s);
void take(int (*)(double));
template <class T> struct S { int (*p)(T) = __builtin_addressof(h); };

void g2() {
  int (*p3)(int);
  p3 = __builtin_addressof(h);
  take(__builtin_addressof(h));
}

template <class T> int (*k())(T) { return __builtin_addressof(h); }
template int (*k<int>())(int);
#endif
