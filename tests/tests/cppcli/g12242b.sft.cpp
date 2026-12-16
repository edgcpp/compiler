//remark:C++/CLI nontrivial property type constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I { void f(); };
ref struct S { ~S(); };

value struct V {
  property I p1 {
    I get();
  }
  property S p2 {
    S get();
  }
};


