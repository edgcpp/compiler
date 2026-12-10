//remark:C++/CLI generic parameter constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


generic<typename T> void f(T) {
  T x[3];
}

