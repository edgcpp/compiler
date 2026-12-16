//remark:C++/CLI static constructor parsing
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {
        static I(){}
        static void foo() {}
        static I::*ptm1 = &I::I;
};
