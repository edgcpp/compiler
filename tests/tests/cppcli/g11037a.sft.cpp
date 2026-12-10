//remark:C++/CLI sealed and abstract
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

struct B1 sealed {
  virtual void f();
};

struct B2 {
  virtual void f() sealed;
  virtual void g() abstract;
};

struct D1 abstract: B2 {
  virtual void g() {}
};

#ifdef NEG
B2 b;

D1 d;

struct D2: B1 {};

struct D3: B2 {
  void f();
};
#endif
