//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct B {
  virtual property int p {
    int get();
  }
};

ref struct D: B {
  virtual property int p {
    int get() override;
  }
};


