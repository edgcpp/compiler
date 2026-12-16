//remark:C++/CLI finalizers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class C {
  ~C(), !C();
};

ref struct S {
  (!S)(), (~S)();
};

((S::!S)()) {}

