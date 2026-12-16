//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  int get();
  property int p {
    int get();
  }
};

void f(S s) {
int i = s.p;
}

