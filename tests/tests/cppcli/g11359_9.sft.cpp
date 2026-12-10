//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct S {
  static event D^ e {
    void add(D^);
    void remove(D^);
    void raise();
  }
};

void f(D ^d, S ^s) {
  S::e += d;
  s->e -= d;
  s->S::e += d;
  S::e();
  s->e();
  s->S::e();
}

