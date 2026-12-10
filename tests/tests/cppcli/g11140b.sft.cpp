//remark:C++/CLI explicit conversion operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


ref struct S {
  explicit operator int();
  operator int();
};

