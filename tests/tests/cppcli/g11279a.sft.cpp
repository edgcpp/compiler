//remark:C++/CLI types and sizeof
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

value struct S {};

int main() {
  int i = sizeof(S);
#ifdef NEG
  int x[sizeof(S)];
#endif
}

