//remark:C++/CLI selective overriding
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct B { void f(); };
interface struct C1: B {};
interface struct C2: B {};
ref struct D: C1, C2 {
  virtual void g1() = C1::f;
  virtual void g2() = C2::f;
};

