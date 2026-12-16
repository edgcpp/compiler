//remark:C++/CLI definitions of static member functions of interface classes
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface class I {
        static I();
        static int i=0;
};

static I::I()
{
        I::i = 7;
}

int main()
{
        return 7-I::i;
}
