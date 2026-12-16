//remark:C++/CLI delegate operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate int D();

void f(D ^d) {
  d+d;
  d-d;
}
