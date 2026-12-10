//remark:constexpr temp w/ dtor - static init
//type:rp
//options_all:--c++20

// The initial attempt to fix GH #668 caused a regression where the front end
// would incorrectly use dynamic initialization for namespace-scope variables
// with a non-trivial destructor.  This test checks that the temporary
// regression has been fixed.

int dummy_global = 0;

struct A {
  constexpr A() : i(99) { }
  constexpr A(int j) : i(j) { }
  ~A() { ++dummy_global; }
  int i = 42;
};
struct B {
  A a;
  int j;
};

extern A a1, a2;
extern B b3, b4;
int val1 = 0, val2 = 0, val3 = 0, val4 = 0;
struct Early {
  Early() {
    val1 = a1.i;
    val2 = a2.i;
    val3 = b3.a.i;
    val4 = b4.a.i;
  }
} early;

A a1{};
A a2 = {22};
B b3 = {{}, 1};
B b4 = {A{33}, 1};

int failures = 0;
extern "C" int printf(char const*, ...);
void check(char const* name, int actual, int expected) {
  if (actual != expected) {
    ++failures;
    printf("FAILED: %s: %d instead of %d\n", name, actual, expected);
  }
}

int main() {
  check("val1", val1, 99);
  check("val2", val2, 22);
  check("val3", val3, 99);
  check("val4", val4, 33);
  return failures;
}
