//type:fn
//options:--c++17 --clang --clang_version=210000 --no_c++11_sfinae
//remark:[GH #764] Unfoldable wide _BitInt constants in template substitution
// The front end holds an integer constant in 128 bits.  Without C++11 SFINAE
// rules, template substitution folds the operations of a template argument
// expression itself, and it used to assert that each one folded.  One whose
// exact result does not fit in 128 bits (see gh-764-negative.sft.c) now makes
// substitution fail.  gh-764-template.sft.cpp has the cases that still fold.

typedef unsigned _BitInt(256) u256;

template<int N> void f1(char (*)[(-(u256)N > 0) ? 1 : 2]);
template<int N> void f2(char (*)[((u256)1 - (u256)(N + 2) > 0) ? 1 : 2]);
template<int N> void f3(char (*)[((u256)(N + 0) > 0) ? 1 : 2]);
template<typename T, T N> void f4(char (*)[((u256)1 + N > 0) ? 1 : 2]);

void g() {
  f1<1>(0);                                             // Error.
  f2<0>(0);                                             // Error.
  f3<-1>(0);                                            // Error.
  f4<int, -2>(0);                                       // Error.
}
