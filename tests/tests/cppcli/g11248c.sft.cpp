//remark:C++/CLI interior_ptr and pin_ptr
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

void f(interior_ptr<int>^) {}

typedef interior_ptr<interior_ptr<int>> iipi;

pin_ptr<int> g();
