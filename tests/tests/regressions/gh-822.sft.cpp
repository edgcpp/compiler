//type:rp
//options:--c++11:--c++17:--c++20:--c++20 --g++ --gnu_version=150000:--c++20 --clang_version 210100:--ms_c++20 --microsoft_version 1950
// The top-level cv-qualifiers of a parameter are not part of the function type
// ([dcl.fct]/5): Inside a function, they are those written in its definition.
// Previously, a member function of a class template also used those of the
// declaration in the class.  Each failing check prints its line number.
extern "C" int printf(const char *, ...);
int fails;
void check_(bool b, int line) {
  if (!b) {
    printf("check on line %d failed\n", line);
    ++fails;
  }
}
#define check(b) check_(b, __LINE__)

template<class T> bool is_const(T &) { return false; }
template<class T> bool is_const(const T &) { return true; }

struct A { int v; };
template<class T> struct B {
  B(const T);
  void nondependent(const int);
  void dependent(const T);
  void pointer(T *const);
  void is_volatile(volatile T);
  static void class_type(const A);
  void operator=(const int);
  template<class U> void member_template(const U, const int);
  void mixed(const int, int, const T);
  void only_in_definition(T, int);
  void in_both(const T, const int);
  void in_class(const T a) { check(is_const(a)); }
  auto trailing(const int a) -> decltype((a));
  friend void friend_in_class(const int a, B *) { check(is_const(a)); }
  friend void friend_outside(const int, B *);
  struct N {
    void nondependent(const int);
    void dependent(const T);
  };
};
// "a += 1" was previously an error.
template<class T> B<T>::B(T a) { a += 1; check(!is_const(a)); }
template<class T> void B<T>::nondependent(int a) {
  a += 1;
  check(!is_const(a));
}
template<class T> void B<T>::dependent(T a) { a += 1; check(!is_const(a)); }
template<class T> void B<T>::pointer(T *a) { a += 1; check(!is_const(a)); }
template<class T> void B<T>::is_volatile(T a) {
  T &r = a;  // Previously an error.
  check(r == 1);
}
template<class T> void B<T>::class_type(A a) {
  a.v = 1;
  check(!is_const(a));
}
template<class T> void B<T>::operator=(int a) { a += 1; check(!is_const(a)); }
template<class T> template<class U>
void B<T>::member_template(U a, int b) {
  a += 1;
  b += 1;
  check(!is_const(a) && !is_const(b));
}
template<class T> void B<T>::mixed(int a, const int b, T c) {
  a += 1;
  c += 1;
  check(!is_const(a) && is_const(b) && !is_const(c));
}
template<class T> void B<T>::only_in_definition(const T a, const int b) {
  check(is_const(a) && is_const(b));
}
template<class T> void B<T>::in_both(const T a, const int b) {
  check(is_const(a) && is_const(b));
}
template<class T> auto B<T>::trailing(const int a) -> decltype((a)) {
  static const int i = 0;
  check(is_const(a));
  return i;
}
template<class T> void B<T>::N::nondependent(int a) {
  a += 1;
  check(!is_const(a));
}
template<class T> void B<T>::N::dependent(T a) {
  a += 1;
  check(!is_const(a));
}
void friend_outside(int a, B<int> *) { a += 1; check(!is_const(a)); }

// A "const" that comes from the template argument is kept.
template<class T> struct C { void f(T); void g(const T); };
template<class T> void C<T>::f(T a) { check(is_const(a)); }
template<class T> void C<T>::g(T a) { check(is_const(a)); }

// Partial and explicit specializations.
template<class T> struct D;
template<class T> struct D<T *> { void f(const T, const int); };
template<class T> void D<T *>::f(T a, int b) {
  a += 1;
  b += 1;
  check(!is_const(a) && !is_const(b));
}
template<> void B<char>::nondependent(int a) { a += 1; check(!is_const(a)); }

// Parameter pack.
template<class ...T> struct E { void f(const int, T..., const int); };
template<class ...T> void E<T...>::f(int a, T..., int b) {
  a += 1;
  b += 1;
  check(!is_const(a) && !is_const(b));
}

// The elements of a parameter pack can have different qualifiers.
template<class ...T> struct G {
  int f(const T...);
  template<class ...U> int g(const U...);
};
template<class ...T> int G<T...>::f(T ...a) {
  int d[] = {is_const(a)...};
  return d[0] * 100 + d[1] * 10 + d[2];
}
template<class ...T> template<class ...U> int G<T...>::g(U ...a) {
  int d[] = {is_const(a)...};
  return d[0] * 100 + d[1] * 10 + d[2];
}

// Static member functions declared with the same typedef.
typedef void Func(int);
template<class T> struct H {
  static Func f;
  static Func g;
};
template<class T> void H<T>::f(const int a) { check(is_const(a)); }
template<class T> void H<T>::g(int a) { a += 1; check(!is_const(a)); }

// A parameter that is not const is moved from rather than copied.
struct M {
  int copied;
  M() : copied(0) {}
  M(const M &) : copied(1) {}
  M(M &&) : copied(0) {}
};
template<class T> struct F {
  M m;
  F(const M);
};
template<class T> F<T>::F(M a) : m(static_cast<decltype(a) &&>(a)) {}

int main() {
  int i = 0;
  A a = {0};
  B<int> b(1);
  b.nondependent(1);
  b.dependent(1);
  b.pointer(&i);
  b.is_volatile(1);
  B<int>::class_type(a);
  b = 1;
  b.member_template(1, 2);
  b.mixed(1, 2, 3);
  b.only_in_definition(1, 2);
  b.in_both(1, 2);
  b.in_class(1);
  b.trailing(1);
  friend_in_class(1, &b);
  friend_outside(1, &b);
  B<int>::N n;
  n.nondependent(1);
  n.dependent(1);
  C<const int> c;
  c.f(1);
  c.g(1);
  D<int *> d;
  d.f(1, 2);
  B<char>('a').nondependent(1);
  E<> e0;
  e0.f(1, 2);
  E<int, char> e2;
  e2.f(1, 2, 'c', 4);
  check((G<int, const int, char>().f(1, 2, 'c') == 10));
  check((G<const int, int, char>().f(1, 2, 'c') == 100));
  check((G<>().g<int, char, const int>(1, 'c', 2) == 1));
  H<int>::f(1);
  H<int>::g(1);
  check(F<int>(M()).m.copied == 0);
  return fails;
}
