//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  static property int default[int] {
    int get(int);
  }
};

