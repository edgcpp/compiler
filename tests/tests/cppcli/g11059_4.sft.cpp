//remark:C++/CLI static member operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct A {};

ref struct S {
  static operator int(A^);
};

