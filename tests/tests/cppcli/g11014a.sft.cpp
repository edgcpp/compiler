//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  static property int *p1;
  virtual property int p2 {
    int get();
  }
};

