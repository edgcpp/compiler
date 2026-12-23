//type:fn
//options:--c++11 --g++ --gnu_version=150000:--c++20 --g++ --gnu_version=150000:--c++11 --clang_version 210000:--c++20 --clang_version 210000
//remark:An lvalue result of a class type that cannot be copied is an error
// The class result of a GNU statement expression is copied if it is an lvalue,
// even if it is a local variable of the statement expression.  Previously
// these cases were accepted, because the lvalue was moved from.

struct A {
  A();
  A(const A &) = delete;
  A(A &&);
};
A ga;
void f(A &r) {
  A a1 = ({ A a; a; });
  A a2 = ({ r; });
  A a3 = ({ ga; });
  ({ r; });
}

// No copy constructor is generated for a class with a move constructor.
struct B {
  B();
  B(B &&);
};
void f(B &r) {
  B b = ({ r; });
}

// The same with a trivial move constructor.
struct C {
  int i;
  C() = default;
  C(const C &) = delete;
  C(C &&) = default;
};
void f(C &r) {
  C c = ({ r; });
}

class D {
  D(const D &);
public:
  D();
  D(D &&);
};
void f(D &r) {
  D d = ({ r; });
}

template<class T> void t(T &r) {
  T t1 = ({ r; });
}
template void t(A &);
