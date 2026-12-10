//remark:C++/CLI requirements to use "virtual" explicitly
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I1 { virtual void f(); };
interface struct I2 { virtual void f(); };

ref class X: I1, I2 {
  void f() = I2::f;
  void f() sealed = I1::f;
};
