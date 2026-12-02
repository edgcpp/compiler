//type:cp
//options:--c++23
//remark:auto casts to non-class types in generated C++
//
// In generated C++, an auto cast to a non-class type was put out as a cast to
// the deduced type.  That type could not always be named where the cast
// appears: It could be written through a typedef that is ambiguous there, or
// be a local or unnamed enumeration type.

inline namespace {
  using INT = int;
  using PTR = int*;
  using BOOL = bool;
  using DBL = double;
  enum E { e0 };
  using EN = E;
  struct S { int m; };
  using PM = int S::*;
  auto f(INT i) { return i; }
  auto p(PTR q) { return q; }
  auto g(EN x) { return x; }
  INT gi = 1;
  BOOL gb = true;
  DBL gd = 1.5;
  PM pm = &S::m;
  constexpr INT ci = 3;
}
using INT = void;
using PTR = void;
using BOOL = void;
using DBL = void;
using EN = void;
using PM = void;

auto v1 = auto{f(0)};
auto v2 = auto(f(0));
auto v3 = auto{p(nullptr)};
auto v4 = auto{g(e0)};
auto v5 = auto{gi} + auto(gd);
auto v6 = auto{pm};
bool b1 = auto{gb} && !auto(gb);
int b2 = auto{gb} ? -auto{gi} : ~auto(gi);
int a1[auto{ci}];
static_assert(auto{ci} == 3 && auto(ci) == 3);

enum { u0 } ue;
auto u1 = auto{ue};
auto lf() { enum L { l0 }; return l0; }
auto l1 = auto{lf()};
auto l2 = auto(lf());
auto lam = [] { enum { q } v = q; return v; };
auto l3 = auto{lam()};

int arr[3];
void fn();
auto d1 = auto(arr);
auto d2 = auto{fn};

int h(int n) { return auto{n} + auto(n); }
template<class T> T t(T x) { return auto{x} + auto(x); }
int t1 = t(gi);

auto c1 = auto((fn(), gd));
auto c2 = auto{(fn(), gd)};

// Without the parentheses, these statements would be declarations.
struct C { int m; int operator()(int) { return m; } };
void st(int i, int *q, C c, int (*pf)(int)) {
  (auto(i));
  (auto(q))[0];
  (auto(pf))(0);
  (auto(c));
  (auto(c))(0);
}
