//remark:C++/CLI virtual trivial events
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct R {
  virtual event D^ E;
};

