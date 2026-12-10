//remark:C++/CLI initonly static data members
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  static S();
  initonly static int sm;
};

//void f() { S::sm = 0; }
static S::S() {
#ifndef NEG
  S::sm = 0;
#endif
}
