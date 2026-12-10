//remark:C++/CLI "static initonly" instead of "initonly static"
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class S {
  static literal int x = 3;
};
