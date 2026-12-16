//remark:C++/CLI parameter arrays
//options:--cppcli;fp:--cppcli --parse;fp:-DNEG --cppcli;fn
//eccp_command:eccp_cp_gen_be

void f(... cli::array<int, 1>^ p);
#ifdef NEG
void f(... cli::array<int, 1> p);
#endif
