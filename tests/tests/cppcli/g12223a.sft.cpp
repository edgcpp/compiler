//remark:C++/CLI named overriding of member generics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
generic <class T>
public interface struct GI
{
        generic <class U>
        int foo();
};

generic <class T>
public value struct GV : public GI<int>
{
        generic <class U>
        virtual int foo() = GI<int>::foo
        {
                return 0;
        }
};
