//remark:C++/CLI delegate types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

delegate int D(int);

int g(int);

void f(D d) {
  D x(g);
}

