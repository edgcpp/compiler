//remark:C++/CLI using-declarations in managed class types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

  ref struct B { void f(); };
  ref struct D: B {
    using B::f;  // Now an error.
  };

