//remark:C++/CLI scoped enum operators
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

enum struct E: short { e, f, g };
E x = +E::g;
E y = -x;
E z = ~(E::e&y);

#ifdef NEG
E err = !E::e;
#endif
