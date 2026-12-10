//remark:C++/CLI static constructors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class C {
  static (C)();
};
static (C::C)() {}

ref struct S {
  static S();
};
static S::S() {}

