//remark:C++/CLI finalizers
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  void !S() const;
};

ref class C {};

C::!C() {}

ref struct X {
  static !X() {}
};

ref struct Y {
  virtual !Y() {}
};

ref struct Z {
  !Y() sealed;
};

