//remark:C++/CLI in-class initializers
//options:--cppcli --c++0x;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  static int z = y;
  static int y = []()->int { int x =2; return x; }();
  static void *x = nullptr;
};

