//remark:C++/CLI generic overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

generic <class T>
public interface class I
{
        generic <class U>
        int foo(U);
        int foo(T);
};

public ref class A : public I<int>
{
public:

        virtual int foo(int)
        {
                System::Console::WriteLine("A::foo");
                return 1;
        }
        generic <class T>
        virtual int foo( T t )
        {
                return 2;
        }
};


int main()
{
        int retval = 0;

        A^ a = gcnew A;
        I<int>^ i = gcnew A;
        retval += i->foo(10) - 1;
        retval += i->foo<int>(10) - 2;

        Console::WriteLine("Return Code: {0}", retval );
        return retval;
}
