//remark:C++/CLI member modifier constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class C {
  virtual void f() new sealed;
};

