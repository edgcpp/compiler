//remark:C++/CLI literal/initonly fields
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  literal int const L = 13;
  initonly int const X;
};

