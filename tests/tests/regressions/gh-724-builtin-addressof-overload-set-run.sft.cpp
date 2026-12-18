//type:rp
//options_all:-tused
//options:--c++11 --gnu_version 150300:--c++20 --clang_version 190100:--ms_c++20 --microsoft_version 1950
//remark:__builtin_addressof gives the address of the selected function

// A template-id, and in GCC and Microsoft modes an overload set.

template <class T> int f(T) { return 1; }
template <> int f(long) { return 2; }
int h(int) { return 3; }
int h(double) { return 4; }
struct A {
  static int s(int) { return 5; }
  static int s(double) { return 6; }
  static int x(int) { return 7; }
  int x(double) { return 8; }
};

int (*p1)(int) = __builtin_addressof(f<int>);
#if TEST_NUMBER != 2
// GCC and Microsoft modes: overload sets, resolved by the destination type.
int (*p2)(int) = __builtin_addressof(h);
int (*p3)(double) = __builtin_addressof(A::s);
// A set of static and nonstatic member functions: the static one matches.
int (*p6)(int) = __builtin_addressof(A::x);
int call(int (*fp)(double)) { return fp(0.0); }
#endif

int main() {
  int fails = 0;
  auto p4 = __builtin_addressof(f<long>);
  if (p1 != &f<int> || p1(0) != 1) ++fails;
  if (p4(0L) != 2) ++fails;
#if TEST_NUMBER != 2
  int (*p5)(double);
  p5 = __builtin_addressof(h);
  if (p2 != static_cast<int (*)(int)>(&h) || p2(0) != 3) ++fails;
  if (p3(0.0) != 6) ++fails;
  if (p5(0.0) != 4) ++fails;
  if (call(__builtin_addressof(h)) != 4) ++fails;
  if (p6(0) != 7) ++fails;
#endif
  return fails;
}
