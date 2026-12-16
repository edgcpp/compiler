//remark:C++/CLI selective overriding
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B {
  virtual void f() = 0;
};
ref struct D: B {
  virtual void B::f() = B::f;
};

