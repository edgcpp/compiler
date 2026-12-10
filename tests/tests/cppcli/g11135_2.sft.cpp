//remark:C++/CLI selective overriding
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be



// negative!

interface struct I1 {
  void f();
};
interface struct I2 {
  void g();
};
ref struct D: I1, I2 {
  void f() = I1::x, y;
};

