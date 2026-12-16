//remark:C++/CLI value class types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

value struct S { int i, j; };
S s = { 1, 2 };
S t = s;
