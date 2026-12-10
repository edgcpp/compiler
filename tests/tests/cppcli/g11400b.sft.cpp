//remark:C++/CLI managled class member constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


ref struct S {
  void f() {
    []()->void{}();
    struct L {};
    ref class C {};
  }
};

