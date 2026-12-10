//remark:C++/CLI named overriding displaces implicit overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
public interface struct IFoo
{
        int foo();

        interface struct IBoo
        {
                int foo();
        };
};

public ref class R : IFoo, IFoo::IBoo
{
        public:

        virtual int foo() = IFoo::foo
        {
                Console::WriteLine("foo");
                return 0;
        }

        virtual int boo() = IFoo::IBoo::foo
        {
                Console::WriteLine("bar");
                return 0;
        }
};


int main() {
        IFoo::IBoo ^t = gcnew R;
        int nret = 0;
        nret += t->foo();

        IFoo ^t1 = gcnew R;
        nret += t1->foo();

        return nret;
}
