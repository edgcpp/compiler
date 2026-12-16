//remark:C++/CLI parameter arrays
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

void f(... cli::array<int, 0>^ p);
void g(... cli::array<int, 2>^ p);
void h(... cli::array<int, 3>^ p);
