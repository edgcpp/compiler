//remark:C++/CLI interface overriding diagnostics
//options:--cppcli;fn:--cppcli -DOKAY;fp
//eccp_command:eccp_cp_gen_be

interface struct I { void f(); };
interface struct J { int f(); };
ref struct R: I, J {
  virtual int f();  // Implements J::f
#ifdef OKAY
  virtual void g() = I::f;
#endif
};
