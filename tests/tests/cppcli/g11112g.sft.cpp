//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  static property int p[int] {
    int get(int) { return 1; }
  }
  property int p[double] {
    int get(double) { return 2; }
  }
};

int f(S ^h) {
  return h->p[1] + S::p[1] + h->p[1.9];
}

