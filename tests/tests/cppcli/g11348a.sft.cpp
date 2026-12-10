//remark:C++/CLI default-indexed properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct C {
  property int default[double] {
    int get(double);
  }
};

int f(C ^hc) {
  return hc[2.0];
}
