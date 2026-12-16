//remark:C++/CLI cv-qualified initonly members
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class R {
  initonly int volatile i;
};

