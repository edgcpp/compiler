//remark:C++/CLI delegate types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate int F();
void f(ref struct F ^dg) {
}
