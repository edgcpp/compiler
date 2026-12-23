//type:fp
//options:--c++11:--c++17 --g++ --gnu_version=150000:--c++20 --clang --clang_version=190100

// The address of a lifetime-extended temporary in a constant expression.
// Before the fix, each address constant could designate its own copy of the
// temporary, so the comparisons below failed.

int &&r1 = 42;
int &&r2 = 42;
constexpr const int *p1 = &r1;
constexpr const int *p1_copy = p1;
static_assert(&r1 == &r1, "");
static_assert(p1 == &r1, "");
static_assert(p1 == p1_copy, "");
static_assert(&r1 != &r2, "");
static_assert(p1 != &r2, "");

// Addresses that are passed to and returned from constexpr functions.
constexpr bool is_r1(const int *p) { return p == &r1; }
constexpr int *get_r1() { return &r1; }
constexpr int *id(int *p) { return p; }
static_assert(is_r1(&r1), "");
static_assert(is_r1(p1), "");
static_assert(!is_r1(&r2), "");
static_assert(get_r1() == p1, "");
static_assert(id(&r1) == &r1, "");

// Subobjects.
struct S { int v; int a[3]; };
S &&s = S{1, {2, 3, 4}};
constexpr int *elem = &s.a[2];
static_assert(elem == s.a + 2, "");
static_assert(elem - s.a == 2, "");
static_assert(&s.a[1] + 1 == elem, "");
static_assert(&s.a[2] > &s.a[0], "");
static_assert(&s.v != &s.a[0], "");

// Addresses in class objects.
struct R { int *p; int &r; };
constexpr R r = { &r1, r1 };
constexpr R r_copy = r;
static_assert(r.p == &r.r, "");
static_assert(r_copy.p == &r1, "");
static_assert(&r_copy.r == r.p, "");
struct M { int *p = &r1; int &r = r1; };
constexpr M m{};
static_assert(m.p == &m.r, "");
static_assert(m.p == &r1, "");

// "const" temporaries: the value can be used too.
constexpr const int &c = 43;
constexpr const int *cp = &c;
static_assert(cp == &c, "");
static_assert(*cp == 43, "");
constexpr const int *get_c() { return &c; }
static_assert(get_c() == cp, "");

// A temporary that contains its own address.
struct N {
  N *self;
  constexpr N() : self(this) {}
};
N &&n = N();
constexpr N *np = &n;
static_assert(np == &n, "");

void f() {
  static int &&r = 42;
  static S &&s = S{1, {2, 3, 4}};
  static const int &c = 42;
  constexpr int *p = &r;
  static_assert(p == &r, "");
  static_assert(&s.a[2] - &s.a[0] == 2, "");
  static_assert(&c == &c, "");
  static_assert(&r != &r1, "");
}
