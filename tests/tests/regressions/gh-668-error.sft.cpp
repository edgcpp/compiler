//remark:constexpr temp w/ dtor - error case
//type:cn
//options_all:--c++20 -c

// Test that the destructor of a temporary is still evaluated in a constant
// expression, so a destructor that isn't a constant expression is correctly
// diagnosed.

struct A {
  A() = default;
  int x;
  constexpr ~A() { throw 1; }
};
constexpr int f(const A&) { return 0; }
constexpr int n = f({}); // error: expression must have a constant value

int z = n; // Avoid warning about unused `n`
