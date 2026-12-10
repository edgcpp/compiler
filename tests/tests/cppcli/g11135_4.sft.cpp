//remark:C++/CLI selective overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct B {
  virtual void F() {}
  virtual void F(int i) {}
}; 
ref struct D1: B {
  virtual void F() override {}
};
ref struct D2: B {
  virtual void F() override {} 
  virtual void G(int i) = B::F {}
};
ref struct D3: B {
  virtual void F() new = B::F {}
};

