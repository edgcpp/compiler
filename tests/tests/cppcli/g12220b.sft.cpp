//remark:C++/CLI named overriding displaces implicit overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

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
                return 0;
        }

        virtual int boo() = IFoo::IBoo::foo
        {
                return 0;
        }
};
