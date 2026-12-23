//type:fp
//options:--c++11:--c++20:--c++20 --g++ --gnu_version=150000:--c++20 --clang_version 210100:--ms_c++20 --microsoft_version 1950
// An argument for the ellipsis parameter of an inherited constructor is not
// passed on by the generated constructor of the derived class.  Previously,
// there was no diagnostic for that, or there was an ambiguity error if the base
// class also had a default constructor.
struct A {
  A();
  A(...);
};
struct B : A { using A::A; };
B b1{3};      // Warning.
B b2(1, 2);   // Warning.

struct V { constexpr V(int, ...) {} };
struct W : V { using V::V; };
struct X : W { using W::W; };
W w1(1);      // No warning.
W w2(1, 42);  // Warning.
X x1(1);      // No warning.
X x2(1, 42);  // Warning (once).
W *pw = new W(1, 42);         // Warning.
constexpr W w3(1, 42);        // Warning.
V v1(1, 42);                  // No warning.
int size = sizeof(W(1, 42));  // No warning.
