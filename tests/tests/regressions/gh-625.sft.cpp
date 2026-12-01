//type:rp
//options:--c++17 --g++ --gnu_version=110300:--c++11
//remark:Zeroing of members omitted from nested or "?"/"," aggregate inits

// A member omitted from a braced aggregate initializer whose other parts
// need code (here, a constructor call) was left uninitialized when the
// aggregate initialized part of an enclosing initializer or was an operand of
// a "?" or "," operator.  Each check runs on a stack filled with garbage.
// An omitted pointer to data member must become a null pointer, which is not
// all zero bits under some ABIs.

struct Ctor { int v; Ctor(); };
Ctor::Ctor() : v(7) {}

struct Pair { Ctor c; int k; };
struct Triple { Ctor c; int k; int m; };
struct Plain { int x; int y; };
struct Outer { Pair p; int z; };
struct Outer3 { Triple t; int z; };
struct Empty { Empty() { } };
struct PtmEmpty { Empty e; int Empty::*k; };
struct PtmPair { Ctor c; int Ctor::*k; };
struct PtmArr { Ctor c; int Ctor::*k[2]; };
struct PtmOuter { PtmPair p; int Ctor::*m; };
struct PtmWrap { PtmPair p; };
struct PtmDeep { PtmWrap w; };
struct PtmWrapArr { PtmPair p[2]; };
struct EmptyN { int n; EmptyN() { } };
struct PtmEmptyN { EmptyN e; int EmptyN::*k; };
struct PtmWrapN { PtmEmptyN s; };
#if __cplusplus >= 201703L
struct PtmDerived : PtmPair { };
#endif

int one() { return 1; }
Pair make() { Pair p = { Ctor(), 9 }; return p; }

void dirty() {
  volatile int junk[256];
  for (int i = 0; i < 256; i++) junk[i] = 5;
}

int comma() { Pair a = (one(), Pair{}); return a.k; }
int cond(bool b) { Pair a = b ? Pair{} : make(); return a.k; }
int cond_false(bool b) { Pair a = b ? make() : Pair{}; return a.k; }
int nested_cond(bool b) {
  Pair a = b ? (b ? Pair{} : make()) : make();
  return a.k;
}
Pair ret(bool b) { return b ? Pair{} : make(); }
int plain() { Plain a = (one(), Plain{one()}); return a.y; }
int array() { Pair a[2] = { Pair{}, Pair{} }; return a[0].k + a[1].k; }
int array_comma() { Pair a[2] = { (one(), Pair{}), Pair{} }; return a[0].k; }
int member() { Outer a = { Pair{}, one() }; return a.p.k + a.z - 1; }
int member_cond(bool b) {
  Outer a = { b ? Pair{} : make(), one() };
  return a.p.k;
}
int outer_cond(bool b) {
  Outer a = b ? Outer{ Pair{}, one() } : Outer{ make(), 0 };
  return a.p.k;
}
// The constant part of the nested initializer must be kept.
int kept() {
  Outer3 a = { Triple{ Ctor(), 5 }, one() };
  return a.t.k == 5 && a.t.m == 0 ? 0 : 1;
}

void g() { }
int ptm_empty() { PtmEmpty a = (g(), PtmEmpty{}); return a.k != nullptr; }
int ptm_comma() { PtmPair a = (one(), PtmPair{}); return a.k != nullptr; }
int ptm_array() {
  PtmPair a[2] = { PtmPair{}, PtmPair{} };
  return a[0].k != nullptr || a[1].k != nullptr;
}
int ptm_array_member() {
  PtmArr a = (one(), PtmArr{});
  return a.k[0] != nullptr || a.k[1] != nullptr;
}
int ptm_nested() {
  PtmOuter a = (one(), PtmOuter{ PtmPair{} });
  return a.p.k != nullptr || a.m != nullptr;
}
// The pointer to data member is omitted from a nested initializer.
int ptm_inner() { PtmWrap a = (one(), PtmWrap{{}}); return a.p.k != nullptr; }
int ptm_inner_empty() {
  PtmWrapN a = (g(), PtmWrapN{{}});
  return a.s.k != nullptr;
}
int ptm_inner_cond(bool b) {
  PtmWrap a = b ? PtmWrap{{}} : PtmWrap{{}};
  return a.p.k != nullptr;
}
int ptm_deep() {
  PtmDeep a = (one(), PtmDeep{{{}}});
  return a.w.p.k != nullptr;
}
int ptm_inner_array() {
  PtmWrapArr a = (one(), PtmWrapArr{{{}, {}}});
  return a.p[0].k != nullptr || a.p[1].k != nullptr;
}
int ptm_inner_elems() {
  PtmWrap a[2] = { PtmWrap{{}}, PtmWrap{{}} };
  return a[0].p.k != nullptr || a[1].p.k != nullptr;
}
int ptm_base() {
#if __cplusplus >= 201703L
  PtmDerived a = (one(), PtmDerived{{}});
  return a.k != nullptr;
#else
  return 0;
#endif
}

#define CHECK(code, call) dirty(); if ((call) != 0) return code

int main() {
  CHECK(1, comma());
  CHECK(2, cond(true));
  CHECK(3, nested_cond(true));
  CHECK(4, ret(true).k);
  CHECK(5, plain());
  CHECK(6, array());
  CHECK(7, array_comma());
  CHECK(8, member());
  CHECK(9, member_cond(true));
  CHECK(10, outer_cond(true));
  CHECK(11, kept());
  CHECK(12, cond_false(false));
  CHECK(13, ptm_empty());
  CHECK(14, ptm_comma());
  CHECK(15, ptm_array());
  CHECK(16, ptm_array_member());
  CHECK(17, ptm_nested());
  CHECK(18, ptm_inner());
  CHECK(19, ptm_inner_empty());
  CHECK(20, ptm_inner_cond(true));
  CHECK(21, ptm_deep());
  CHECK(22, ptm_inner_array());
  CHECK(23, ptm_inner_elems());
  CHECK(24, ptm_base());
  return 0;
}
