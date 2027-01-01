//type:rp
//options:--c++11 --g++ --gnu_version=150000:--c++17 --g++ --gnu_version=150000:--c++20 --g++ --gnu_version=150000:--c++11 --clang_version 210000:--c++20 --clang_version 210000
//remark:The class result of a GNU statement expression is copied if an lvalue
// If the last expression of a statement expression is an lvalue of class type,
// GCC and Clang copy it, even if it names a local variable of the statement
// expression.  Previously the front end moved from it, whatever the lvalue
// was.  An xvalue is moved from, and the copy of a prvalue is elided.  Each
// failing check prints its line number.
extern "C" int printf(const char *, ...);

int copies, moves, fails;

struct S {
  int v;
  S() : v(1) {}
  S(const S &s) : v(s.v) { ++copies; }
  S(S &&s) : v(s.v) { s.v = 0; ++moves; }
  S &operator=(const S &s) { v = s.v; return *this; }
  ~S() { v = -1; }
};

void check(const S &source, const S &result, int c, int m, int line) {
  if (copies != c || moves != m || source.v != (m ? 0 : 1) || result.v != 1) {
    printf("check on line %d failed: %d copies, %d moves, source %d, "
           "result %d\n", line, copies, moves, source.v, result.v);
    ++fails;
  }
}

// Initialize a variable from the statement expression "({ ... })", and check
// that this copied or moved the lvalue "source", or did neither.
#define TEST(source, c, m, ...)                                              \
  do {                                                                       \
    (source).v = 1;                                                          \
    copies = moves = 0;                                                      \
    S result = ({ __VA_ARGS__; });                                           \
    check(source, result, c, m, __LINE__);                                   \
  } while (0)
#define COPIED(source, ...) TEST(source, 1, 0, __VA_ARGS__)
#define MOVED(source, ...) TEST(source, 0, 1, __VA_ARGS__)
#define ELIDED(source, ...) TEST(source, 0, 0, __VA_ARGS__)

struct H {
  S m;
  S a[2];
  static S s;
  void members() {
    COPIED(m, m);
    COPIED(m, this->m);
    COPIED(s, s);
  }
};
S H::s;

S g;
H h;
S *p = &g;
S &lvalue() { return g; }
S &&xvalue() { return static_cast<S &&>(g); }
S prvalue() { return S(); }

void variables(bool b, S param, S &ref, S &&rref) {
  static S st;
  S outer;
  COPIED(g, g);
  COPIED(st, st);
  COPIED(outer, outer);
  COPIED(outer, (outer));
  COPIED(outer, __extension__ outer);
  COPIED(param, param);
  COPIED(ref, ref);
  COPIED(rref, rref);
  // The local variable is destroyed before "result" is checked.
  COPIED(g, S local; local);
  COPIED(outer, ({ outer; }));
  COPIED(outer, S local; ({ S inner; outer; }));
}

void other_lvalues(bool b) {
  S outer;
  COPIED(g, *p);
  COPIED(g, lvalue());
  COPIED(h.m, h.m);
  COPIED(h.a[1], h.a[1]);
  COPIED(outer, b ? outer : g);
  COPIED(outer, (void)0, outer);
  COPIED(outer, outer = g);
}

void rvalues() {
  S outer;
  MOVED(g, xvalue());
  MOVED(outer, static_cast<S &&>(outer));
  MOVED(h.m, static_cast<H &&>(h).m);
  ELIDED(g, S());
  ELIDED(g, prvalue());
}

template<class T> void templates(T param) {
  T outer;
  COPIED(g, g);
  COPIED(param, param);
  COPIED(outer, outer);
  COPIED(g, T local; local);
  MOVED(outer, static_cast<T &&>(outer));
}

// The class of the lvalue is instantiated only for the statement expression.
template<class T> struct X {
  T t;
  X(const X &x) : t(x.t) {}
  X(X &&x) : t(static_cast<T &&>(x.t)) {}
};
S x_storage;
X<S> &x_ref() { return reinterpret_cast<X<S> &>(x_storage); }
void instantiation() {
  copies = moves = 0;
  x_storage.v = 1;
  ({ x_ref(); });
  check(x_storage, S(), 1, 0, __LINE__);
}

void lambdas() {
  S outer;
  outer.v = 1;
  auto by_ref = [&] { return ({ outer; }); };
  copies = moves = 0;
  S r1 = by_ref();
  check(outer, r1, 1, 0, __LINE__);
  auto by_copy = [=]() mutable {
    copies = moves = 0;
    S r2 = ({ outer; });
    check(outer, r2, 1, 0, __LINE__);
  };
  by_copy();
}

// The result is copied also if it is not used to initialize a variable.
void contexts() {
  S outer;
  copies = moves = 0;
  ({ outer; });
  check(outer, S(), 1, 0, __LINE__);
  copies = moves = 0;
  const S &ref = ({ outer; });
  check(outer, ref, 1, 0, __LINE__);
  copies = moves = 0;
  int i = ({ outer; }).v;
  check(outer, S(), 1, 0, __LINE__);
  if (i != 1) ++fails;
}

#ifndef __clang__
// GCC considers an explicit copy constructor.  Previously the front end
// rejected the first statement expression before C++17, and called no
// constructor in C++17 and later modes.
struct E {
  int v;
  E() : v(1) {}
  explicit E(const E &e) : v(e.v) { ++copies; }
};
void explicit_constructor() {
  E e;
  copies = moves = 0;
  E r(({ e; }));
  if (copies != 1 || r.v != 1) {
    printf("explicit copy constructor not called\n");
    ++fails;
  }
}
#endif  /* !defined(__clang__) */

int main() {
  S s1, s2, s3;
  variables(true, s1, s2, static_cast<S &&>(s3));
  other_lvalues(true);
  rvalues();
  templates(s1);
  h.members();
  instantiation();
  lambdas();
  contexts();
#ifndef __clang__
  explicit_constructor();
#endif  /* !defined(__clang__) */
  return fails;
}
