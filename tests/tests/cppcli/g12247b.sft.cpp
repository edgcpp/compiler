//remark:C++/CLI void as a generic argument diagnostic
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

generic<typename T> ref struct S {};

void f(S<void> ^h);
