//type:fn
//options:--c++11:--c++17 --g++ --gnu_version=150000:--c++20 --clang --clang_version=190100

// Constants that designate a mutable lifetime-extended temporary share one
// object, but its value is not a constant, not even through a pointer or
// reference to const.  Temporaries with equal values are different objects.

struct S { int v; int a[2]; };

int &&r1 = 42;
int &&r2 = 42;
S &&s = S{1, {2, 3}};
constexpr const int *p = &r1;
constexpr const int &cr = r1;
constexpr const S &cs = s;

constexpr int v1 = r1;                    // Error.
constexpr int v2 = *p;                    // Error.
constexpr int v3 = cr;                    // Error.
constexpr int v4 = cs.a[1];               // Error.
constexpr S v5 = cs;                      // Error.
static_assert(*p == 42, "");              // Error.
constexpr int read_r1() { return *p; }
constexpr int v6 = read_r1();             // Error.

static_assert(&r1 == &r2, "");            // Error.
static_assert(p != &r1, "");              // Error.

void f() {
  static int &&lr = 42;
  constexpr int v7 = lr;                  // Error.
  static_assert(&lr == &r1, "");          // Error.
}
