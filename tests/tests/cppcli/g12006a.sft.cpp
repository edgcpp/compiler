//remark:C++/CLI diagnostic position on invalid array<...> instance
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

value struct V { V(int i); };
void g(array<V%> ^h) {
}

