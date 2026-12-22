//type:fp
//options:--c++23 --multi_trans_unit
//source_files:common.h tu-2.C tu-3.C
//require:COMPILE_MULTIPLE_TRANSLATION_UNITS 1
//remark:Deduction through inherited constructors and alias templates
// Deduction through an inherited constructor or an alias template uses
// guides transformed from those of the class template.  Such generated
// guides do not correspond to anything in another translation unit: one
// made here from "C(int) -> C<char>" used to be matched with the declared
// guide "B(int) -> B<char>" in tu-2.C (and diagnosed as incompatible), and
// the transformed guide templates in tu-3.C used to cause an abort.
#include "common.h"

int i;
static_assert(same<decltype(B(1)), B<char>>);
static_assert(same<decltype(A(&i)), C<int>>);
