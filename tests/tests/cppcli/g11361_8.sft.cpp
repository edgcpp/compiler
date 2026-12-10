//remark:C++/CLI scoped enum operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

enum class E { e };

bool b1= (E::e == E::e);
bool b2= (E::e != E::e);
bool b3= (E::e < E::e);
