//remark:C++/CLI initonly initializers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  initonly static Object ^h1 = one;
  static const int one = 1;
};
