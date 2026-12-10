//remark:C++/CLI delegate class synthesis (error recovery)
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct B
{
  void foo() {}
};

delegate void B::foo();
