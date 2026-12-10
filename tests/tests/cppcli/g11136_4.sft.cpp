//remark:C++/CLI static constructors
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class C {
  static (C)(), operator int();
};

