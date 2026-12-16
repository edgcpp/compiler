//remark:C++/CLI events
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  delegate void E();
  static event E^ ping {
    void raise();
  }
};

