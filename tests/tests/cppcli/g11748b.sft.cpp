//remark:C++/CLI generic parameter constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

generic<typename T> void f(T) {
  T *p1;
  T ^h1;
  T &r1;
  T &&r2;
  T %r3;
}

