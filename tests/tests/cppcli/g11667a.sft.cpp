//remark:C++/CLI interface compliance
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I { void f(); };
ref struct R: I {};  // Error: R doesn't implement I::f
