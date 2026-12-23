//type:rp
//options:--c++11:--c++17 --g++ --gnu_version=150000:--c++20 --clang --clang_version=190100

// A reference with static storage duration that is bound to a temporary
// extends the lifetime of that temporary, and every address of it must be the
// address of that one object.  Before the fix, a constant that took the
// address (e.g., "int *p = &r;") designated a copy that had the same initial
// value.  Temporaries with equal values must remain different objects.

int errors;

#define CHECK(cond) do { if (!(cond)) ++errors; } while (0)

struct B { int b; };
struct D : B {
  int d;
  constexpr D(int x, int y) : B{x}, d(y) {}
};
struct S { int v; int a[2]; };

// Scalars, including two temporaries with the same value.
int &&r1 = 42;
int &&r2 = 42;
int *p1 = &r1;
int *p2 = &r2;
const int *cp1 = &r1;
static const int &cr1 = r1;     // Must not make the temporary "const".
int *const kp1 = &r1;
volatile int &&vr = 42;
volatile int *vp = &vr;

// Members, elements, and base class subobjects.
S &&s1 = S{42, {1, 2}};
S &&s2 = S{42, {1, 2}};
S *sp1 = &s1;
S *sp2 = &s2;
int *mp1 = &s1.v;
int *mp2 = &s2.a[1];
int (&&ra)[3] = {1, 2, 3};
int *ap = &ra[1];
int *end = ra + 3;
int (*pra)[3] = &ra;
D &&d = D(1, 2);
B *bp = &d;
B &br = d;

// Addresses in aggregates.
struct R { int &r; const int *p; };
R agg[2] = { { r1, &r1 }, { r2, &r2 } };
int *arr[4] = { &r1, &r2, &r1, &s1.v };

// A temporary that holds the address of another temporary.
int *&&rp = &r1;
int **pp = &rp;

// "const" temporaries.
const int &c1 = 42;
const int &c2 = 42;
const int *cp = &c1;

// A temporary that contains its own address (the front end recursed without
// limit when copying the constant).
struct N {
  N *self;
  int v;
  constexpr N(int i) : self(this), v(i) {}
};
N &&n = N(3);
N *np = &n;

template<class T> struct TS { static T &&r; static T *p; };
template<class T> T &&TS<T>::r = 42;
template<class T> T *TS<T>::p = &r;

constexpr bool is_r1(const int *p) { return p == &r1; }
int *get_r1() { return &r1; }

void test_namespace_scope() {
  CHECK(p1 == &r1 && cp1 == &r1 && &cr1 == &r1 && kp1 == &r1);
  CHECK(is_r1(p1) && !is_r1(p2) && get_r1() == p1);
  CHECK(p2 == &r2 && p1 != p2);
  r1 = 1;
  r2 = 2;
  CHECK(*p1 == 1 && *cp1 == 1 && cr1 == 1 && *p2 == 2);
  *kp1 = 3;
  CHECK(r1 == 3 && r2 == 2);
  vr = 4;
  CHECK(*vp == 4);

  CHECK(sp1 == &s1 && sp2 == &s2 && sp1 != sp2);
  s1.v = 5;
  s2.a[1] = 6;
  CHECK(*mp1 == 5 && s2.v == 42 && *mp2 == 6 && s1.a[1] == 2);
  ra[1] = 7;
  CHECK(*ap == 7 && (*pra)[1] == 7 && end == ra + 3 && end - ap == 2);
  d.b = 8;
  CHECK(bp->b == 8 && &br == bp && bp == &d);

  CHECK(&agg[0].r == &r1 && agg[0].p == &r1);
  CHECK(&agg[1].r == &r2 && agg[1].p == &r2);
  CHECK(arr[0] == &r1 && arr[1] == &r2 && arr[2] == &r1 && arr[3] == &s1.v);
  CHECK(pp == &rp && *pp == &r1);
  rp = &r2;
  CHECK(*pp == &r2);

  CHECK(cp == &c1 && &c1 != &c2);
  n.v = 9;
  CHECK(n.self == &n && np == &n && np->self->v == 9);
  TS<int>::r = 10;
  CHECK(*TS<int>::p == 10 && TS<int>::p == &TS<int>::r);
}

// Local static references.  The addresses are used by the function itself, by
// other local static variables, and by other functions.
void test_local_static() {
  static int &&r = 42;
  static int &&q = 42;
  static int *p = &r;
  static const int *cp = &r;
  static S &&s = S{1, {2, 3}};
  static int *mp = &s.a[1];
  int *autop = &r;
  struct L {
    static int *addr() { return &r; }
    static int *static_addr() { static int *lp = &r; return lp; }
  };
  auto lambda = [] { return &r; };
  CHECK(p == &r && cp == &r && autop == &r && p != &q);
  CHECK(L::addr() == &r && L::static_addr() == &r && lambda() == &r);
  r = 5;
  CHECK(*p == 5 && *cp == 5 && *autop == 5 && *lambda() == 5 && q == 42);
  s.a[1] = 6;
  CHECK(*mp == 6 && mp == &s.a[1]);

  static const int &c = 42;
  static const int *ccp = &c;
  const int *autocp = &c;
  auto clambda = [] { return &c; };
  CHECK(ccp == &c && autocp == &c && clambda() == &c);

  static N &&n = N(4);
  static N *np = &n;
  n.v = 7;
  CHECK(n.self == &n && np == &n && np->self->v == 7);

  // The temporary refers to string literals.
  struct Str { const char *s; char a[4]; };
  static Str &&str = Str{"abc", "xyz"};
  static Str *strp = &str;
  CHECK(strp == &str && strp->s[1] == 'b' && strp->a[2] == 'z');
  str.s = "def";
  CHECK(strp->s[1] == 'e');
}

template<class T> void test_template() {
  static T &&r = 42;
  static T *p = &r;
  T *autop = &r;
  r = 5;
  CHECK(p == &r && autop == &r && *p == 5);
}

inline void test_inline() {
  static int &&r = 42;
  static int *p = &r;
  r = 5;
  CHECK(p == &r && *p == 5);
}

#if __cplusplus >= 201703L
inline int &&inline_ref = 42;
inline int *inline_ptr = &inline_ref;
template<class T> T &&var_templ = 42;
template<class T> T *var_templ_ptr = &var_templ<T>;
auto &&[b1, b2] = S{1, {2, 3}};
int *bind1 = &b1;
int *bind2 = &b2[1];

void test_cpp17() {
  inline_ref = 1;
  CHECK(inline_ptr == &inline_ref && *inline_ptr == 1);
  var_templ<int> = 2;
  CHECK(var_templ_ptr<int> == &var_templ<int> && *var_templ_ptr<int> == 2);
  b1 = 3;
  b2[1] = 4;
  CHECK(*bind1 == 3 && *bind2 == 4);
}
#else /* Before C++17. */
void test_cpp17() {}
#endif /* C++17 or later. */

int main() {
  test_namespace_scope();
  test_local_static();
  test_template<int>();
  test_template<long>();
  test_inline();
  test_cpp17();
  return errors != 0;
}
