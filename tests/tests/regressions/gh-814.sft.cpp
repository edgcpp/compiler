//type:rp
//options:--c++11:--c++14:--c++17:--c++20:--c++23:--c++11 --g++ --gnu_version=80000:--c++20 --g++ --gnu_version=150000:--c++14 --clang_version 70000:--c++20 --clang_version 210100:--ms_c++20 --microsoft_version 1950
// Initialization by an inherited constructor is a single function call
// (P0136R1, [class.inhctor.init]/1), so an argument passed by value is not
// copied or moved again on its way to the base class constructor.  Previously
// the generated constructor of the derived class passed on its parameters as
// xvalues, which resulted in an additional copy or move.  Each failing check
// prints its line number.
extern "C" int printf(const char *, ...);
int fails;
void check_(bool b, int line) {
  if (!b) {
    printf("check on line %d failed\n", line);
    ++fails;
  }
}
#define check(b) check_(b, __LINE__)

int copies, moves, dtors, live;
struct A {
  int v;
  A *self;  // Detects a bitwise copy.
  A(int i) : v(i), self(this) { ++live; }
  A(const A &a) : v(a.v), self(this) { ++copies; ++live; }
  A(A &&a) : v(a.v), self(this) { a.v = -1; ++moves; ++live; }
  ~A() { ++dtors; --live; }
};
void reset() { copies = moves = dtors = 0; }
#define check_counts(c, m, d) \
  check(copies == (c) && moves == (m) && dtors == (d))

struct B {
  int got;
  bool same;
  B(A a, int i = 5) : got(a.v + i), same(a.self == &a) {}
};
struct D : B { using B::B; };
// The constructor is inherited through two classes.
struct E : D { using D::D; };
// The constructor is inherited from a virtual base class.
struct V : virtual B { using B::B; };
struct W : V { using V::V; };
// Inheriting class template and inherited constructor template.
template<class T> struct TD : T { using T::T; };
struct M {
  int got;
  template<class T> M(T t, A a) : got(a.v + sizeof(t)) {}
};
// A cv-qualified parameter, and parameters of reference type.
struct Q {
  int got;
  Q(const A a, A &&b, A &c) : got(a.v + b.v) { c.v = 9; }
};
// The inherited constructor was already selected: There is no second overload
// resolution, which would be ambiguous.
struct R {
  int which;
  R(A) : which(1) {}
  R(A &&) : which(2) {}
};
struct X { X(A) { throw 1; } };

#if __cplusplus >= 201703L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L)
// The parameters are initialized directly from the prvalues, so the type need
// not be movable.  Previously an error.
struct NM {
  int v;
  NM(int i) : v(i) {}
  NM(NM &&) = delete;
};
struct N {
  int got;
  N(NM a, NM b = NM(4)) : got(a.v + b.v) {}
};
void test_nonmovable() {
  TD<N> n1(NM(1)), n2(2, 3);
  check(n1.got == 5);
  check(n2.got == 5);
}
#else
void test_nonmovable() {}
#endif

#if __cplusplus >= 201402L
// The parameters are also the same object in a constant evaluation.
struct CA {
  int v;
  CA *self;
  int *copies;
  constexpr CA(int i, int *c) : v(i), self(this), copies(c) {}
  constexpr CA(const CA &a) : v(a.v), self(this), copies(a.copies) {
    ++*copies;
  }
};
struct CB {
  int got;
  constexpr CB(CA a) : got(a.self == &a ? a.v : -1) {}
  constexpr CB(CA a, int n);
};
struct CD : CB { using CB::CB; };
struct CE : CD { using CD::CD; };
constexpr int const_copies() {
  int n = 0;
  CA a(7, &n);
  CD d(a);
  CE e(a);
  return d.got == 7 && e.got == 7 ? n : -1;
}
static_assert(const_copies() == 2, "");
// A recursive call maps the same parameters again.
constexpr int sum(CA a, int n) { return n == 0 ? a.v : CD(a, n-1).got + a.v; }
constexpr CB::CB(CA a, int n) : got(sum(a, n) + a.v) {}
constexpr int const_recursion() {
  int n = 0;
  CA a(1, &n);
  return CD(a, 3).got;
}
static_assert(const_recursion() == 8, "");
// The parameter is still alive when the members of the derived class are
// initialized, and a modification by the inherited constructor is visible.
struct PB {
  const CA *p;
  constexpr PB(CA a) : p(&a) { a.v += 1; }
};
struct PD : PB {
  using PB::PB;
  int x = p->v;
};
struct PE : PD {
  using PD::PD;
  int y = p->v;
};
constexpr int const_lifetime() {
  int n = 0;
  PE e(CA(4, &n));
  return e.x * 10 + e.y;
}
static_assert(const_lifetime() == 55, "");
#endif

int main() {
  {
    A a(1), b(2), c(3);
    reset(); { D d(a); check_counts(1, 0, 1); check(d.got == 6 && d.same); }
    reset(); { D d(a, 2); check_counts(1, 0, 1); check(d.got == 3); }
    reset(); { E e(a); check_counts(1, 0, 1); check(e.got == 6 && e.same); }
    reset(); { V v(a); check_counts(1, 0, 1); check(v.got == 6 && v.same); }
    reset(); { W w(a); check_counts(1, 0, 1); check(w.got == 6 && w.same); }
    reset();
    { TD<B> t(a); check_counts(1, 0, 1); check(t.got == 6 && t.same); }
    reset(); { TD<M> t('c', a); check_counts(1, 0, 1); check(t.got == 2); }
    reset();
    {
      TD<Q> q(a, static_cast<A &&>(b), c);
      check_counts(1, 0, 1);
      check(q.got == 3 && c.v == 9);
    }
    reset(); { TD<R> r(a); check_counts(1, 0, 1); check(r.which == 1); }
    reset();
    try { TD<X> x(a); check(false); } catch (int) { check_counts(1, 0, 1); }
    reset();
    { D d(static_cast<A &&>(b)); check_counts(0, 1, 1); check(d.got == 7); }
  }
  check(live == 0);
  test_nonmovable();
  return fails;
}
