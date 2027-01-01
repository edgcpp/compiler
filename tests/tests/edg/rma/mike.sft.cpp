//options_all:-r -x -tused --disable-expensive-check=checking_pragmas
//options: --strict;cp

template <class T> class A { T t; };
struct S {
  void f() { A<int> ai; }
} s;

