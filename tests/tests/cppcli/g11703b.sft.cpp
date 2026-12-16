//remark:C++/CLI in-class initializers for static data members
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

int x;
value struct A {
  static int num = {x};
};

