//remark:C++/CLI requirements to use "virtual" explicitly
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class B {
  virtual void f() abstract new;
};

ref class D: B {
  virtual void f() override sealed;
};

