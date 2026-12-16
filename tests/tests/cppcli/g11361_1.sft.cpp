//remark:C++/CLI scoped enum operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

enum struct E { e };
int i = sizeof(E::e);
