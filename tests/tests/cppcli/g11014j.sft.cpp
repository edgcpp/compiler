//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  static property int p {
    virtual int get();
  }
};

ref struct S2 {
  virtual property int p {
    static int get();
  }
};

