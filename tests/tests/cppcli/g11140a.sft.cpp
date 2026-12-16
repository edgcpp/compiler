//remark:C++/CLI explicit conversion operators
//options:--cppcli;fp:--c++0x;fn:--c++;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  explicit operator int();
};

