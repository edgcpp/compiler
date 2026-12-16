//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B {
  static property int p;
};
ref struct D: B {
  static property int set_p;
};
