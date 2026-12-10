//remark:C++/CLI constraint extension for metadata
//options:-DNEG;fn:;fn
//options_all:--cppcli --set_flag=pending_generic_constraint_specifier_enabled
//eccp_command:eccp_cp_gen_be

generic<typename T> ... void f(T);
value struct VS {};
generic<typename T> where T: ref class void f(T);

#ifdef NEG
void g() {
  f(gcnew VS);
}
#endif

