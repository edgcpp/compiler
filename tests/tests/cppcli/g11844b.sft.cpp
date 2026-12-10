//remark:Specialization and generics
//type:fn
//options_all:--cppcli 
//eccp_command:eccp_cp_gen_be

generic<class T> void f(T) {}
template<> void f(int) {}
