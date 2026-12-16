//remark:C++/CLI types and sizeof
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

interface struct SI {
};

void f(SI ^p) {
  sizeof(p);
#ifdef NEG
  int x[sizeof(p)];
  sizeof(*p);
#endif
}

