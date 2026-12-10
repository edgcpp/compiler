//remark:C++/CLI static constructors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  S();
  static S();
};

class C {
  friend static S::S();
  friend S::S();
  static int i;
};

S::S() {
  C::i = 1;
}

static S::S() {
  C::i = 2;
}

