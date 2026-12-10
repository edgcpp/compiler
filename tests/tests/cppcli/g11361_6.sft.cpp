//remark:C++/CLI scoped enum operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

enum struct E: short { e, f, g };
E x = E::g|E::f;
E y = x^E::f;
E z = E::e&y;
