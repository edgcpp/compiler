//remark:C++/CLI
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

 generic <typename T> ref struct GR {
     void (__cdecl *pf1)(T);          // error
     T (__cdecl *pf2)();              // error
     void func(void (__cdecl *)(T));  // error
  };
