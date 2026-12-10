//remark:C++/CLI static conversion operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

struct S {
  static operator bool(S);
};

