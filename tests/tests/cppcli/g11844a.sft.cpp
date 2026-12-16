//remark:Specialization and generics
//type:fn
//options_all:--cppcli 
//eccp_command:eccp_cp_gen_be

// C3637

template <class T> void tf();
generic <class T> void gf();

struct S
{
   friend void tf<int>() {}   // C3637
   friend void gf<int>() {}   // C3637
};
