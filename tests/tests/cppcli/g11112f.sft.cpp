//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  property int p[int] {
    int get(int);
  }
  property double p[double] {
    double get(double);
  }
};

int S::p::get(int) { return 1; }
double S::p::get(double) { return 2.0; }

int f(S ^h) {
  return h->p[1.2]+ h->p[1];
}
