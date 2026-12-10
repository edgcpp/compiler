//remark:C++/CLI static constructors
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  static operator int(), (S)();
};

