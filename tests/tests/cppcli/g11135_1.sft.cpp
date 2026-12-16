//remark:C++/CLI selective overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct I1 {
  virtual void f();
};
interface struct I2 {
  virtual void g();
};
ref struct D: I1, I2 {
  virtual void f() = I1::f, I2::g;
};

