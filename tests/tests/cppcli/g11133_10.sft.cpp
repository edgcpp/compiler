//remark:C++/CLI delegate types
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

ref struct RS {
  delegate int F();
};

value struct VS {
  delegate int F();
};

#ifdef NEG
struct S {
  delegate int F();
};
#endif

