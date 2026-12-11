//remark:constexpr temp w/ dtor
//type:rp
//options_all:--c++20
//cases:11

extern "C" void abort();

int dtor_called = 0;

struct A {
  constexpr A() : i(99) { }
  constexpr A(int j) : i(j) { }
  ~A() { ++dtor_called; }
  int i = 42;
};
struct B {
  A a;
  int j;
};

void f(A) { }
void g(B) { }
int  h(A a) { return a.i; }

#if TEST_NUMBER == 10
int n = h({});
#elif TEST_NUMBER == 11
B b = { {}, h({}) }; // First `{}` not destroyed until program shutdown.
                     // Second `{}` destroyed quickly; that's what is checked.
#endif

int main() {
  // The bug that this is testing, where the destructor of a temporary object
  // with a constexpr constructor was never called, affected tests 1, 4, and 5.
  // Tests 2, 3, and 6 are here to verify that related code doesn't have the
  // same bug.  And tests 7, 8, and 9 verify that subobjects of aggregates are
  // handled correctly.
#if TEST_NUMBER == 1
  f({});
#elif TEST_NUMBER == 2
  f(A{});
#elif TEST_NUMBER == 3
  f(A());
#elif TEST_NUMBER == 4
  f({1});
#elif TEST_NUMBER == 5
  f(A{2});
#elif TEST_NUMBER == 6
  f(A(3));
#elif TEST_NUMBER == 7
  g({{}, 1});
#elif TEST_NUMBER == 8
  g({{4}, 1});
#elif TEST_NUMBER == 9
  g({A{5}, 1});
#elif TEST_NUMBER == 10 || TEST_NUMBER == 11
  // Global declarations above.
#else
  #error Too many test runs
#endif
  if (dtor_called != 1) abort();
}
