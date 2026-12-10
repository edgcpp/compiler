//remark:C++/CLI events
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


delegate int D();
ref class C {
  event D ping;
};

