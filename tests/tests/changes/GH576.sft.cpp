//type:cp
//options:--c++23
//remark:auto casts and closure-type typedefs in generated C++
//
// In generated C++, an auto cast to a closure type for which no typedef had
// been put out, like auto{[](int a) { return a; }} or auto{m} with m declared
// in a for-init, was put out with the unnamed closure type written as if it
// were a class name.  An auto cast of a const closure variable used the
// typedef put out for the variable's type, which is const.  Also, a typedef
// for the closure type of a variable declared in a condition or range-based
// for statement was put out inside the declaration.

int i = 3;
template<class T> constexpr int size(T&&) { return sizeof(T); }
struct C { C(); C(const C&); int v; };
auto g() { return [](int a) { return a; }; }

static_assert(auto{[](int a) { return a; }}(2) == 2);
static_assert(auto{auto{[] { return 1; }}}() == 1);
static_assert(size(auto{[] {}}) > 0);
int x = auto{[](int a) { return a + i; }}(2);
int y = sizeof(auto{[] {}}) + size(auto{[] {}});
auto h1 = auto{[] { return 1; }};
int z = auto{g()}(2) + auto(g())(3);

int f1() {
  int j = 1;
  return auto{[&] { return i + j; }}() +
         auto{[j]() mutable { return ++j; }}() +
         auto{[](auto a) { return a; }}(j) +
         auto{[c = C()] { return c.v; }}();
}

template<class T> T f2() { return auto{[] { return T(1); }}(); }
int w = f2<int>();

int f3() {
  int n = 0;
  for (auto m = [n = 0]() mutable { return ++n; }; auto{m}() < 3; auto(m)()) {
    n += m();
  }
  for (const auto c = [k = 0]() mutable { return ++k; }; n < 9; ++n) {
    n += auto{c}();
  }
  for (auto m = [c = C()] { return c.v; }; n < 12; ++n) {
    n += auto{m}() + auto(m)();
  }
  for (auto m = g(); n < 15; ++n) {
    n += auto{m}(1);
  }
  return n;
}

int f4() {
  return [m = [n = 0]() mutable { return ++n; }]() mutable {
    return auto{m}() + m();
  }();
}

int f6() {
  const auto c = [n = 0]() mutable { return ++n; };
  return auto{c}() + auto(c)();
}

struct B { int v; B(int); B(const B&); int operator()(int) const; };
B b(1);
int u = auto{b}(1) + auto(b)(2) + auto{B(i)}(3) + auto(B{i})(4);

// The class type is still put out when the operand of the auto cast is a
// prvalue folded by a constexpr constructor call.
struct A { int x; constexpr A(int n) : x(n) {} };
constexpr A ca{3};
int f7() {
  return auto{A{2}}.x + auto{A(2)}.x + auto(A{2}).x + auto(A(2)).x +
         auto{ca}.x + auto(ca).x;
}
static_assert(auto{auto{A{4}}}.x == 4);
A a1 = auto{A{5}};

struct R {
  struct It {
    int n;
    auto operator*() { return g(); }
    It& operator++() { ++n; return *this; }
    bool operator!=(It o) const { return n != o.n; }
  };
  It begin() { return {0}; }
  It end() { return {2}; }
};

int f5() {
  int n = 0;
  if (auto m = [] { return 1; }) {
    n += m() + auto{m}();
  }
  switch (auto m = [] { return 2; }; m()) {
    default:
      n += m();
  }
  while (auto m = [] { return 3; }) {
    n += m();
    break;
  }
  for (auto m : R{}) {
    n += m(1) + auto{m}(2);
  }
  return n;
}
