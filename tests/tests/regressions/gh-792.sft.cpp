//type:rp
//options:--c++20 --g++ --gnu_version=150000:--c++17 --g++ --gnu_version=150000:--c++11 --g++ --gnu_version=80100:--c++20 --clang --clang_version=210100:--ms_c++20 --microsoft_version 1950
// Designators that name several members of an anonymous struct (a GNU, Clang
// and Microsoft extension) initialize all of them, as in C11 (6.7.2.1p13,
// 6.7.9p19).  Previously only the last one kept its value, and in a struct
// the second designator was reported as out of order.  Each failing check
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

union U {
  char c;
  struct { int x, y, z; };
};

struct S {
  int k;
  struct { int x, y, z; };
  int w;
};

// An anonymous struct nested in another one.
struct N {
  struct {
    struct { int a; };
    int b;
  };
  int c;
};

// An anonymous struct in an anonymous union.  Previously the designators were
// reported as naming no field of the anonymous union.
struct A {
  int k;
  union {
    struct { int x, y, z; };
    char j;
  };
};

// The same anonymous struct, with braces around the anonymous union.
// Previously the designators were reported as naming no field.
struct B {
  union {
    struct { int x, y, z; };
    char j;
  };
  int w;
};

template <typename T> T make() {
  T t = {.x = 1, .y = 2, .z = 4};
  return t;
}

int main() {
  {
    U u = {.x = 1, .y = 2, .z = 4};
    check(u.x == 1 && u.y == 2 && u.z == 4);
  }
  {
    U u = {.x = 1, .z = 4};
    check(u.x == 1 && u.y == 0 && u.z == 4);
  }
  {
    static U u = {.y = 2, .z = 4};
    check(u.x == 0 && u.y == 2 && u.z == 4);
  }
  {
    S s = {.k = 5, .x = 1, .y = 2, .z = 4, .w = 6};
    check(s.k == 5 && s.x == 1 && s.y == 2 && s.z == 4 && s.w == 6);
  }
  {
    S s = {.x = 1, .y = 2};
    check(s.k == 0 && s.x == 1 && s.y == 2 && s.z == 0 && s.w == 0);
  }
  {
    N n = {.a = 1, .b = 2, .c = 3};
    check(n.a == 1 && n.b == 2 && n.c == 3);
  }
  {
    A a = {.x = 1, .y = 2, .z = 4};
    check(a.k == 0 && a.x == 1 && a.y == 2 && a.z == 4);
  }
  {
    B b = {{.x = 1, .y = 2, .z = 4}};
    check(b.x == 1 && b.y == 2 && b.z == 4 && b.w == 0);
  }
  {
    B b = {{{.y = 2}}, 3};
    check(b.x == 0 && b.y == 2 && b.z == 0 && b.w == 3);
  }
  {
    U u = make<U>();
    check(u.x == 1 && u.y == 2 && u.z == 4);
    S s = make<S>();
    check(s.x == 1 && s.y == 2 && s.z == 4);
    A a = make<A>();
    check(a.x == 1 && a.y == 2 && a.z == 4);
  }
  return fails;
}
