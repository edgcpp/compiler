//remark:Default initialization of const members in C++/CLI
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

value struct V {};
ref struct S {
  const V qv;                // MSVC++ 10 accepts this.
#ifdef NEG
  System::Int32 const ix;   
  int const ic;
#endif
  S() {}
};
