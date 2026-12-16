//remark:C++/CLI definitions of static member functions of interface classes
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct S {
  static void f();
};
void S::f() {}

