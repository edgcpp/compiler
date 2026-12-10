//remark:C++/CLI abstract function definitions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  virtual void f() =0 {}
  virtual void g() =0;
};

void S::g() {}
