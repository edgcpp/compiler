//remark:C++/CLI type constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct V sealed {};

generic <class T> where T:V 
ref class GR {};
