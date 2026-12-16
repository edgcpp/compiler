//remark:C++/CLI abstract function definitions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

  interface struct S {
    void f() {}  // Previously accepted.
  };
