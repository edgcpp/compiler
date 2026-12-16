//remark:C++/CLI member modifier constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  virtual ~S() sealed;
  virtual !S() abstract;
};

