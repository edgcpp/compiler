//type:fp
//options:--c++17 --clang --clang_version=210000 --no_c++11_sfinae
//remark:[GH #764] Exact wide _BitInt constants in template substitution
// Without C++11 SFINAE rules, template substitution folds the operations of
// a template argument expression itself.  An operation on a _BitInt type
// wider than the front end's 128-bit holder still folds when the holder can
// hold its exact result.  gh-764-template-negative.sft.cpp has the cases that
// it cannot hold.  The operand of sizeof need not be a constant, so there an
// operation whose result the holder cannot hold is left unfolded.

typedef unsigned _BitInt(256) u256;

template<int N> void f1(char (*)[(-(u256)N == 0) ? 1 : 2]);
template<int N> void f2(char (*)[((u256)3 - (u256)(N + 2) == 0) ? 1 : 2]);
template<int N> void f3(char (*)[((u256)(N + 0) == 5) ? 1 : 2]);
template<typename T, T N> void f4(char (*)[((u256)1 + N == 3) ? 1 : 2]);

template<typename T> void s1(char (*)[sizeof((T)-1)]);
template<int N> void s2(char (*)[sizeof((u256)0 + N)]);
template<int N> void s3(char (*)[sizeof((u256)N)]);
template<int N> void s4(char (*)[sizeof((u256)1 << N)]);
template<int N> void s5(char (*)[sizeof(-(u256)N)]);
template<int N> void s6(char (*)[sizeof((u256)N >> 200)]);

void g() {
  char (*p)[1] = 0;
  f1<0>(p);
  f2<1>(p);
  f3<5>(p);
  f4<int, 2>(p);

  char (*q)[sizeof(u256)] = 0;
  s1<u256>(q);
  s2<-1>(q);
  s3<-1>(q);
  s4<200>(q);
  s5<1>(q);
  s6<-1>(q);
}
