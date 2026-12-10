//remark:C++/CLI overriding semantics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct a {
        virtual void func();
};

interface class b : a {
        virtual void func();
        virtual void ff() = a::func;
};


