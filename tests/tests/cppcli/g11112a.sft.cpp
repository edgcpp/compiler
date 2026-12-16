//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  property int p[int] {
    int get(int);
  }
};

int f(S ^h) {
  return h->p[32];
}
