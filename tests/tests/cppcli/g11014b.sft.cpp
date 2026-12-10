//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  virtual property int p1 {
    int get;
  }
  virtual property int p2 {
    int get(int);
  }
  virtual property int p3 {
    unsigned int get();
  }
  
};

