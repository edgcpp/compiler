//remark:C++/CLI overriding semantics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct a {
        virtual void func();
};

ref struct b : a {
        virtual void func();
        virtual void ff() sealed = a::func;
};


