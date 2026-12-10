//remark:C++/CLI event uses
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

delegate void D();

ref struct S {
  event D^ e {
    void add(D^);
  }
};

void f(S ^s, D ^d) {
  s->e -= d;
}

