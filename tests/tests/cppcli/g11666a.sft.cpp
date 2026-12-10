//remark:C++/CLI interface derivations
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

  interface struct I { void f(); };
  interface struct J: I { int f(); };  // Not an overriding mismatch.
