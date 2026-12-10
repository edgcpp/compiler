//remark:C++/CLI member modifier constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B {
  virtual void f();
};
ref class D: B {
  virtual void f() override sealed;
};

