//remark:C++/CLI constraint extension for metadata
//options:-DNEG;fn:;fp
//options_all:--cppcli --set_flag=pending_generic_constraint_specifier_enabled
//eccp_command:eccp_cp_gen_be

generic<class T> ... ref class X;
ref class C {};
generic<class T> where T: C ref class X;
#ifdef NEG
void f(X<int>%) {}
#endif
