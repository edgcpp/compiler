//remark:C++/CLI overriding semantics
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

interface struct a {
        virtual void func();
};

ref struct b : a {
private:
        virtual void func() sealed;
#ifndef NEG
        virtual void ff() sealed = a::func;
#endif
};
