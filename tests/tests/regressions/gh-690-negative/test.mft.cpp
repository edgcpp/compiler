//type:fn
//options_all:--c++20 --multi_trans_unit
//source_files:tu-2.C
//require:COMPILE_MULTIPLE_TRANSLATION_UNITS 1
//remark:Mismatches checked through a concept from an enclosing scope

// A class template or partial specialization in a namespace scope whose
// constraints name a concept of an enclosing scope was not always matched
// with its counterpart in the other translation unit, so differing
// definitions were accepted.  The mismatches below must all be diagnosed.
template <class T> concept C = true;
template <class T> concept D = true;

namespace m {
  template <class T> requires C<T> struct R { int a; };
  template <C T> struct S { int a; };
  template <class T> struct P;
  template <C T> struct P<T*> { int a; };
  template <class T> requires C<T> struct P<T&> { int a; };
  // Last: after the error for W, partial specializations declared later are
  // not compared.
  template <C T> struct W;
}
