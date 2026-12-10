//remark:C++/CLI overriding rules
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

extern "C" int printf(char const*, ...);

interface struct B { virtual void f(); };

ref struct D1: B {
   virtual void f() { printf("D1::f\n"); }
   virtual void g() = B::f { printf("D1::g\n"); }
};

ref struct D2: B {
   virtual void g() = B::f { printf("D2::g\n"); }
   virtual void f() { printf("D2:f\n"); }
};

#ifdef NEG
ref struct D3: B {
   virtual void f() { printf("D3::f\n"); }
   virtual void g() = B::f { printf("D3::g\n"); }
   virtual void h() = B::f { printf("D3::h\n"); }
};
#endif
