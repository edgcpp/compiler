//remark:C++/CLI constraint matching for virtual override of generics
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B {
  generic<typename T> where T: B
  virtual T f();
};

ref struct D: B {
  generic<typename T> where T: D
  virtual T f() override;
};

