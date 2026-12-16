//remark:C++/CLI interface implementation rules
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {
  void f();
};
ref struct R: I {
internal:
  virtual void f() {}
};

