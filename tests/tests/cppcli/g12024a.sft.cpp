//remark:C++/CLI reverse conversion functions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public ref struct B
{        
        int m;
        B(int i) : m(i) { }
        static operator B^(int i) { return gcnew B(i); }
        static operator int(B^ b) { return b->m; }
};

public ref struct R : B
{
        R(int i) : B(i) { }
};
