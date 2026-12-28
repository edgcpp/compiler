//type:fp
//options:--c++17:--c++20
//options_all:--multi_trans_unit
//source_files:guides.h tu-2.C
//require:COMPILE_MULTIPLE_TRANSLATION_UNITS 1
//remark:Explicit deduction guides used in several translation units
// Class template argument deduction adds implicit deduction guides to the
// explicit ones of each class template.  Matching the explicit guide
// templates with those of the other translation unit used to abort, and the
// nontemplate guides were diagnosed as incompatible with the class template.
// S is deduced in both translation units, N::P only in this one, and F only
// in tu-2.C, which also declares a nontemplate guide of its own for F.
#include "guides.h"

using A = decltype(S(0));
using B = decltype(N::P(0L));
using I = decltype(S("a"));
static_assert(same<A, S<int>> && same<B, N::P<long>>, "");
static_assert(same<I, S<const char *>>, "");

#if __cplusplus > 201703L
using D = decltype(N::C(0L));
using E = decltype(N::C('a'));
static_assert(same<D, N::C<long>> && same<E, N::C<int>>);
#endif
