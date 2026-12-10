//remark:C++/CLI explicit conversion operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {
  explicit operator bool();
};
ref struct S: I {
  virtual explicit operator bool();
};
