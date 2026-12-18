//type:rp
//options:--c++11:--c++20
//remark:Each call with a "{}" class argument gets its own parameter object

// A class parameter with a nontrivial copy constructor is passed as a pointer
// to an object the callee may modify.  When the braced-init-list argument
// folds to a constant ("{}" calling a constexpr default constructor, "{3}" a
// constexpr constructor, or "{S{}}"), that object used to be one static shared
// by every call: a change the callee made to its parameter was seen by the
// next call.

int errors;

struct S {
  int v;
  constexpr S() : v(0) {}
  constexpr S(int x) : v(x) {}
  S(const S &o) : v(o.v) {}
};

struct N {
  int v = 0;
  N() = default;
  N(const N &o) : v(o.v) {}
};

int f(S s) { int r = s.v; s.v = 7; return r; }
int fn(N n) { int r = n.v; n.v = 7; return r; }

struct C {
  int seen;
  C(S s) : seen(s.v) { s.v = 7; }
};

struct M {
  int m(S s) { int r = s.v; s.v = 7; return r; }
  int operator()(S s) { int r = s.v; s.v = 7; return r; }
};

template <class T> int ft(T t) { int r = t.v; t.v = 7; return r; }

// X<int> is not instantiated until the call.
template <class T> struct X {
  T v;
  constexpr X() : v(0) {}
  X(const X &o) : v(o.v) {}
};
int fx(X<int> x);

int (*pf)(S) = f;

int call_f() { return f({}); }
int call_f3() { return f({3}); }
int call_fs() { return f({S{}}); }
int call_fn() { return fn({}); }
int call_ctor() { C c({}); return c.seen; }
int call_member() { M m; return m.m({}); }
int call_op() { M m; return m({}); }
int call_ptr() { return pf({}); }
int call_template() { return ft<S>({}); }
int call_fx() { return fx({}); }
int fx(X<int> x) { int r = x.v; x.v = 7; return r; }

int main() {
  for (int i = 0; i < 2; ++i) {
    if (call_f() != 0) ++errors;
    if (call_f3() != 3) ++errors;
    if (call_fs() != 0) ++errors;
    if (call_fn() != 0) ++errors;
    if (call_ctor() != 0) ++errors;
    if (call_member() != 0) ++errors;
    if (call_op() != 0) ++errors;
    if (call_ptr() != 0) ++errors;
    if (call_template() != 0) ++errors;
    if (call_fx() != 0) ++errors;
  }
  return errors;
}
