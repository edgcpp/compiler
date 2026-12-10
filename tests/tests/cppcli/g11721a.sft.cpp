//remark:C++/CLI initonly static data members
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

value struct X {
  int i, j;
};

ref struct S {
  static S();
  initonly static X sm;
};

//void f() { S::sm = 0; }
static S::S() {
#ifndef NEG
  S::sm.i = 0;
#endif
}
