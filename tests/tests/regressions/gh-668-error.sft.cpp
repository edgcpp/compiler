//remark:constexpr temp w/ dtor - error case
//type:cn
//options_all:--c++20 -c

// The initial attempted fix for GH #668 caused this regression, where the
// constexpr interpreter was failing to call a destructor.  In this test,
// because the destructor call is skipped, the interpreter fails to notice that
// the destructor cannot be constexpr.

struct A {
  A() = default;
  int x;
  constexpr ~A() { throw 1; }
};
constexpr int f(const A&) { return 0; }
constexpr int n = f({}); // error: expression must have a constant value

int z = n; // Avoid warning about unused `n`
