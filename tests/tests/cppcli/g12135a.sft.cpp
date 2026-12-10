//remark:C++/CLI
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public ref struct R1
{
        static explicit operator int(R1^ r) { return 12; }
};

public ref struct R2
{
        static explicit operator int(R2^% r)
        {
                return 13;
        }
};
int main()
{
        R1^ r1 = gcnew R1;
        R2^ r2 = gcnew R2;


        int i = (int)r1;
        int j = (int)r2;

        return !(i == 12 && j == 13);
}

