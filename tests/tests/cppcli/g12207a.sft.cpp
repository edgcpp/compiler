//remark:C++/CLI calling conventions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

delegate void MyDelegate(Int32);

static int nRet = 0;
ref class X
{
public:
        static void __cdecl StaticFunc(Int32 n)
        {
                nRet += n;
        };

        void __cdecl Func(Int32 n)
        {
                nRet += -n;
        };

        virtual void __cdecl VirtualFunc(Int32 n)
        {
                nRet += 2*n;
        };

};

int main()
{
        X ^pX1 = gcnew X(); // Declare instances to which we~Rll delegate
        // Declare and initialize the delegate
        MyDelegate^ MyDeleg01 = gcnew MyDelegate(pX1, &X::Func);
        MyDelegate^ MyDeleg02 = gcnew MyDelegate(pX1, &X::Func);
        MyDelegate^ MyDeleg03 = gcnew MyDelegate(&X::StaticFunc);
        MyDelegate^ MyDeleg04 = gcnew MyDelegate(&X::StaticFunc);
        MyDelegate^ MyDeleg05 = gcnew MyDelegate(pX1, &X::VirtualFunc);

        MyDeleg01(3);
        MyDeleg02(3);
        MyDeleg03(2);
        MyDeleg04(-2);
        MyDeleg05(3);

        return nRet;
};


