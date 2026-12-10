//remark:C++/CLI initonly static data members
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  static S() {}
  initonly static int sm;
};
