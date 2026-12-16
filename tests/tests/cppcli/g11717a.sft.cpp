//remark:C++/CLI parameter arrays and templates
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

template <int N>
       void f(int, ...array<int, N> ^p) {
}
