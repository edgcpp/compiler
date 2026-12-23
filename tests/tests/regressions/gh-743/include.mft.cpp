//type:fn
//options:--c++20 --modules
//source_files:m.h
//remark:A module declaration in a #included file is diagnosed

#include "m.h"
export int f();
