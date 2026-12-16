//remark:C++/CLI named override diagnostic
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B {
  void f();
};

ref struct D: B {
  void g() = B::f;
};

