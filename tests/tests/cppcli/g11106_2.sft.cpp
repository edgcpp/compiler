//remark:C++/CLI literal/initonly fields
//options:--cppcli;fp:-DNEG --cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  initonly int i;
  initonly static int si
#ifndef NEG
    = 0
#endif
  ;
};

