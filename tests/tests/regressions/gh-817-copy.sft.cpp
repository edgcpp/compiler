//type:fp
//options:--c++17 --g++ --gnu_version=150000:--c++20 --g++ --gnu_version=150000:--c++17 --clang_version 210000:--c++20 --clang_version 210000
//remark:Only the copy constructor is needed for an lvalue result
// The class result of a GNU statement expression is copied if it is an lvalue.
// Previously the move constructor was selected, which made the statement
// expressions below errors or gave the wrong constant.

struct A {
  A();
  A(const A &);
  A(A &&) = delete;
};
A ga;
void f(A &r) {
  A a1 = ({ A a; a; });
  A a2 = ({ r; });
  A a3 = ({ ga; });
  ({ a1; });
}

// The same with a trivial copy constructor.
struct B {
  int i;
  B() = default;
  B(const B &) = default;
  B(B &&) = delete;
};
int f(B &r) {
  B b1 = ({ B b{}; b; });
  B b2 = ({ r; });
  return b1.i + b2.i;
}

template<class T> void t(T &r) {
  T t1 = ({ T x{}; x; });
  auto t2 = ({ r; });
}
template void t(A &);
template void t(B &);

struct C {
  int v;
  constexpr C(int i) : v(i) {}
  constexpr C(const C &c) : v(c.v + 1) {}
  constexpr C(C &&c) : v(c.v + 100) { c.v = 0; }
};
constexpr int outer() {
  C c(1);
  C r = ({ c; });
  return r.v * 10 + c.v;
}
constexpr int local() {
  C r = ({ C c(3); c; });
  return r.v;
}
constexpr int xvalue() {
  C c(1);
  C r = ({ static_cast<C &&>(c); });
  return r.v * 10 + c.v;
}
static_assert(outer() == 21);
static_assert(local() == 4);
static_assert(xvalue() == 1010);

// The class is not instantiated for an lvalue that is converted to a pointer.
template<class T> struct I { typename T::type m; };
extern I<int> array[];
I<int> *pointer() { return ({ array; }); }
