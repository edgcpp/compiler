//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct S {
  int p;
  property int p[int] {
    int get(int);
  }
};

int f(S ^h) {
  return h->p[32];
}
