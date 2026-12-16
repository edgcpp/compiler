//remark:C++/CLI delegate types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

typedef int I;
delegate ::I D();

typedef int delegate;
delegate ::I D2();

