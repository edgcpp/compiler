//remark:C++/CLI override mismatch diagnostic
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct R {
  virtual int f();
};
ref struct S: R {
  virtual void f() override;
};
