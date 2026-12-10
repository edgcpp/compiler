/* Created on 02/21/12. */
/* GNATS entry EDGcpfe/12718. */
//options_all:--cppcli
//type:fp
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
