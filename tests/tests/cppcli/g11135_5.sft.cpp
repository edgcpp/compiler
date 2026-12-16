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
  virtual void G() new = B::F {}
#ifndef POS
  virtual void F() override {}  // Error: B::F already overridden.
#endif
};

