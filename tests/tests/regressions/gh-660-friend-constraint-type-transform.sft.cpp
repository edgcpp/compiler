//remark:Type-transforming builtins with dependent operands
//type:fp
//options:--c++20:--c++20 --gnu_version 130000:--c++20 --clang_version 180000

// A type-transforming builtin in the requires-clause of a friend function
// template must survive the instantiation of the enclosing class template
// (which substitutes only the class's parameters) and be applied once the
// friend's own parameter is deduced.
template <class> struct C {
  template <typename T>
  requires __is_base_of(C, __remove_cvref(T))
  friend int operator!(T &&) { return 0; }

  // Another builtin, and operands that are built from T.
  template <typename T>
  requires __is_base_of(C, __decay(T))
  friend int operator~(T &&) { return 0; }
  template <typename T>
  requires __is_base_of(C, __remove_reference(T &&))
  friend int operator+(T &&) { return 0; }
  template <typename T>
  requires __is_base_of(C, __remove_cvref(const T))
  friend int operator-(T &&) { return 0; }
  template <typename T>
  requires __is_base_of(C, __remove_cvref(typename T::self))
  friend int operator*(T &&) { return 0; }
};
struct D : C<int> { using self = D &; };
struct U {};

// d is an lvalue, so T is deduced as D& (T && is a forwarding reference);
// __remove_cvref(D&) is D, which derives from C<int>.
D d;
const D cd;
int x1 = !d;     // T = D&
int x2 = !cd;    // T = const D&
int x3 = !D();   // T = D
int x4 = ~d;
int x5 = +d;
int x6 = -d;
int x7 = *D();   // T::self is D&

// Unrelated types must still be rejected.  For unrelated<C<int>>, C<int> is
// an associated class, so lookup finds the friend and only its constraint
// rejects it; for U, lookup does not find it at all.
template <class> struct unrelated {};
template <class T> concept can_not = requires(T &&t) { !static_cast<T &&>(t); };
static_assert(can_not<D &>);
static_assert(can_not<const D &>);
static_assert(can_not<D>);
static_assert(!can_not<unrelated<C<int>> &>);
static_assert(!can_not<unrelated<C<int>>>);
static_assert(!can_not<U &>);
static_assert(!can_not<U>);

// Builtins that are not idempotent must be applied exactly once, to the
// operand as written: with T = int*, __remove_pointer(T*) is int*, not int.
template <class, class> constexpr bool same = false;
template <class X> constexpr bool same<X, X> = true;
template <class> struct P {
  template <typename T>
  requires same<__remove_pointer(T *), T>
  friend int f1(P, T) { return 0; }
  template <typename T>
  requires same<__remove_pointer(T **), T *>
  friend int f2(P, T) { return 0; }
  template <typename T>
  requires same<__add_pointer(T &), T *>
  friend int f3(P, T) { return 0; }
};
int *ip;
int y1 = f1(P<int>(), ip);
int y2 = f2(P<int>(), ip);
int y3 = f3(P<int>(), ip);

// The same in ordinary function and member templates.
template <typename T>
requires same<__remove_pointer(T *), T>
int g1(T) { return 0; }
template <typename T>
requires same<__add_pointer(T &), T *>
int g2(T) { return 0; }
template <class> struct M {
  template <typename T>
  requires same<__remove_pointer(T **), T *>
  static int h(T) { return 0; }
};
int z1 = g1(ip);
int z2 = g2(ip);
int z3 = M<int>::h(ip);

// The operand uses the class's own parameter, which is fully substituted when
// the class is instantiated.
template <class X> struct MX {
  template <class T>
  requires same<__remove_pointer(X **), X *>
  static int h(T) { return 0; }
  template <class T>
  requires same<__add_pointer(X), int *>
  static int k(T) { return 0; }
};
int w1 = MX<int *>::h(0);
int w2 = MX<int &>::k(0);

// The builtin in a function type rather than a constraint.
template <class> struct R {
  template <class T>
  friend __remove_pointer(T *) r(R, T t) { return t; }
};
static_assert(same<decltype(r(R<int>(), ip)), int *>);
template <class T> __remove_pointer(T *) rt(T t) { return t; }
static_assert(same<decltype(rt(ip)), int *>);
template <class T> int pt(int, __remove_pointer(T *), T) { return 0; }
int w3 = pt(0, ip, ip);   // T is deduced from the last argument only

// A pack expansion, and a generic lambda.
template <class... T>
requires (same<__remove_pointer(T *), T> && ...)
int pk(T...) { return 0; }
int w4 = pk(ip, ip);
auto lam = [](auto t) -> __remove_pointer(decltype(t) *) { return t; };
static_assert(same<decltype(lam(ip)), int *>);
