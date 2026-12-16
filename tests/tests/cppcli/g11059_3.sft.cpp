//remark:C++/CLI static member operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  static operator int(S^);
};

