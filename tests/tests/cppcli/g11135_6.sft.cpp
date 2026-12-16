//remark:C++/CLI selective overriding
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {
  void F();
};

ref struct B {
  virtual void F() {}
  virtual void G() {}
};

ref struct D: B, I {
  virtual void F() new = B::F {}
  virtual void F() = I::F {}  // Error: Duplicate D::F declaration.
};
