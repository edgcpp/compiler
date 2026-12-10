//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B {
  property int P;
};
ref struct D: B {
  double get_P;
  void set_P();
};

