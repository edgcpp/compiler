//remark:C++/CLI constraint extension for metadata
//options:;fn
//options_all:--cppcli --set_flag=pending_generic_constraint_specifier_enabled
//eccp_command:eccp_cp_gen_be

generic<class T> ... ref class X;
void f(X<int>%) {}

