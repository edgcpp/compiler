//remark:C++/CLI error recovery on invalid property declarations
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

using namespace System;
//# Expects: Error: C3813
//# Expects: Error: C3813

__interface IFoo
{
        property int Size
        {
                int get();
                void set(int);
        }
        property String^ Name
        {
                String^ get();
                void set(String^);
        }
};

int main()
{
     IFoo *f;
     return 0;
}
