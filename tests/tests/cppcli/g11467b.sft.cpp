//remark:C++/CLI interfaces implemented by inheritance
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct I { void f(); };
ref struct B { virtual void f() sealed; };
ref struct D: B, I {};

