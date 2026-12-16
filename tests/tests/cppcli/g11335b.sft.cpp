//remark:C++/CLI member modifier constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {
  void f();
};

ref struct D: I {
  void f();
};

