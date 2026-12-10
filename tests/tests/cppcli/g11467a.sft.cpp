//remark:C++/CLI interfaces implemented by inheritance
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct I { void f(); };
interface struct J { void g(); };
interface struct K: J { void f() = J::g; };
ref struct B { virtual void f(); };
ref struct D: I, K, B {
  virtual int f() new;
//  virtual void g(); 
};
