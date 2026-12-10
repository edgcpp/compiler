//remark:C++/CLI __clrcall convention
//options:--cppcli;fp:--cppcli -DNEG;fn:--microsoft;fn
//eccp_command:eccp_cp_gen_be

void __clrcall f(int);
#ifdef NEG
void __clrcall f(int, ...);
#endif
