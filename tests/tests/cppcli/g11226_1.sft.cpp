//remark:C++/CLI finalizers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  !S();
};

S::!S() {}

