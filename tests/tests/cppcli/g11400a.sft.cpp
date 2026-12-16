//remark:C++/CLI managled class member constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

struct S;
ref class C {
  void f() volatile;
  void h() throw();
  friend void g();
  friend struct S;
  int a[10];
  struct N {};
public:
  int x;
};

