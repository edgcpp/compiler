//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct B {
  virtual void get();
  virtual property int p {
    virtual void set(int);
  }
};

ref struct D: B {
  virtual property int p {
    int get();
  }
  virtual void set(int);
};

