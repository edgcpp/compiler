//remark:C++/CLI requirements to use "virtual" explicitly
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class X {
  virtual void f();
};


ref class B: X {
  void f() abstract;
};

ref class D: B {
  void f() override sealed;
};

