//type:rp
//options:--c++20:--c++20 --gnu_version 150200:--c++20 --clang_version 230100:--ms_c++20 --microsoft_version 1950:--c++17
//remark:Zero-initialized braced temporaries are not copied from a static
//
// In the lowered C, a braced temporary with an all-zero value, e.g., the one
// in "return S{};", was initialized by copying a static constant into an
// automatic temporary.  It is now zero-initialized, as for "return S();".
// This checks that each such temporary is zeroed each time it is created,
// including in loops and when it is modified, and that the excluded cases
// (a null pointer to data member, a negative zero, an empty class, arrays
// of arrays, array new) keep their values.  A polymorphic temporary built by
// a constexpr constructor must keep its vptr; in modes without designators
// (--c++17), its constant was checked before its vptr was added.  A zeroed
// temporary of a class with a destructor must still be destroyed.

extern "C" void abort();

struct S { unsigned char data[512]; };
struct P { int a, b; };
struct Q { int x; S s; };
struct T {
  int n[4];
  int bump() { return ++n[0]; }
};
union U { int i; char c[8]; };
struct M { int a; int M::*pm; };
struct F { double d; int i; };
struct E { };
struct R { unsigned char m[4][64]; };
struct V {
  constexpr V() {}
  virtual int f() const { return 1; }
  int x = 0;
};
struct W : V {
  constexpr W() {}
  int f() const override { return 2; }
};

int call(const V &v) { return v.f(); }

int dtors = 0;
struct K {
  int a[64];
  ~K() { ++dtors; }
};
int use_k(K k) { return k.a[5]; }

bool is_zero(const S &s) {
  for (unsigned char c : s.data) {
    if (c != 0) return false;
  }
  return true;
}

S ret_braced() { return S{}; }
S ret_list() { return {}; }
S ret_nested() { return S{{}}; }
S ret_paren() { return S(); }
P ret_p() { return P{}; }
P ret_p00() { return P{0, 0}; }
Q ret_q() { return Q{0, {}}; }
U ret_u() { return U{}; }
M ret_m() { return M{}; }
F ret_f() { return F{-0.0, 0}; }
E ret_e() { return E{}; }
R ret_r() { return R{}; }
W ret_w() { return W{}; }
V ret_v() { return {}; }
K ret_k() { return K{}; }

void expect_zero(S (*f)(), int k) {
  S s;
  s.data[k] = 1;
  s = f();
  if (!is_zero(s)) abort();
}

S check(S s) {
  if (!is_zero(s)) abort();
  s.data[7] = 7;
  return s;
}

S g;

int main() {
  expect_zero(ret_braced, 0);
  expect_zero(ret_list, 1);
  expect_zero(ret_nested, 2);
  expect_zero(ret_paren, 3);
  P p = ret_p();
  if (p.a != 0 || p.b != 0) abort();
  p = ret_p00();
  if (p.a != 0 || p.b != 0) abort();
  Q q = ret_q();
  if (q.x != 0 || !is_zero(q.s)) abort();
  U u = ret_u();
  if (u.i != 0) abort();
  M m = ret_m();
  if (m.a != 0 || m.pm != nullptr) abort();
  F f = ret_f();
  if (f.d != 0 || 1.0 / f.d > 0 || f.i != 0) abort();
  E e = ret_e();
  (void)e;
  R rr = ret_r();
  for (auto &row : rr.m) {
    for (unsigned char c : row) {
      if (c != 0) abort();
    }
  }
  if (call(ret_w()) != 2 || call(W{}) != 2 || call(ret_v()) != 1) abort();
  {
    K k = ret_k();
    if (k.a[5] != 0) abort();
  }
  if (dtors != 1) abort();
  if (use_k(K{}) != 0) abort();
  if (dtors != 2) abort();
  P *pa = new P[3]{};
  for (int i = 0; i < 3; ++i) {
    if (pa[i].a != 0 || pa[i].b != 0) abort();
  }
  delete[] pa;
  int sum = 0;
  for (int i = 0; i < 3; ++i) {
    (void)check(S{});
    sum += T{}.bump();
  }
  if (sum != 3) abort();
  g.data[5] = 5;
  g = S{};
  if (!is_zero(g)) abort();
  const S &r = S{};
  if (!is_zero(r)) abort();
  for (int i = 0; i < 2; ++i) {
    S t = check(i ? S{} : S{{0}});
    if (t.data[7] != 7) abort();
  }
  return 0;
}
