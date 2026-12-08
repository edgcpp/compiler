//type:fp
//options_all:--c++20 --multi_trans_unit
//source_files:decls.h tu-2.C
//require:COMPILE_MULTIPLE_TRANSLATION_UNITS 1
//remark:A concept from an enclosing scope in two translation units

// The templates in namespace scopes were compared across translation units
// before the concepts in the enclosing scopes had been matched, so a type
// constraint naming such a concept was reported as incompatible.
#include "decls.h"
