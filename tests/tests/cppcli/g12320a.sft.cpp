//remark:C++/CLI ellipsis arguments and managed members
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class R {
  void f(int, ...) {}
};

