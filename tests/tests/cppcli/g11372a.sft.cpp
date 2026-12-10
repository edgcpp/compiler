//remark:C++/CLI value class member constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct X {};
struct Y {};

value struct S {
  S(int);
  S();
  S(S&);
  ~S();
  !S();
  void operator=(int);
  virtual void f();
  property X p {
    X get();
  }
  Y y;
};
