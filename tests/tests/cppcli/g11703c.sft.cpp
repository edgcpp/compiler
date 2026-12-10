//remark:C++/CLI in-class initializers
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  static int x = 3;
};
int S::x = 2;

