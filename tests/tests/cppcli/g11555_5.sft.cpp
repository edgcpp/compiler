//remark:C++/CLI overriding semantics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct a {
 virtual void func();
};

interface struct b : a {
 virtual void func();
};

ref struct c : b {
 virtual void func();
 virtual void ff() = a::func; 
};


