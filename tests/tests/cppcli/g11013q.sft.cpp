//remark:C++/CLI scoped enum types
//type:fp
//name:
//options:
//options_all:--cppcli --microsoft_version=1600
//cases:
//source_files:
//input_files:
//output_files:
//ulimit:
//linker_options:
//execution_args:
//script:

typedef unsigned long long U; // sizeof(U) == 8
#define M 0xffffffff // sizeof(int) == 4
enum E : U {
     a = M,    // Ok
     b = a + 1 // Ok (no wrap-around here because a has type U)
};
static_assert( ((U)M + 1) == b, "" );  // Ok
