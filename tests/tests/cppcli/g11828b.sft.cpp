//remark:C++/CLI overriding and quasi-overriding in interfaces
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be


interface struct I {
  virtual System::Object^ f();
};

generic<typename T> where T: ref class
interface struct J {
  virtual T f();
};

generic<typename T> where T: ref class
ref struct R: I, J<T> {
  virtual T f();
  virtual System::Object^ g() = I::f;
};

