/* Created on 12/19/11. */
/* GNATS entry EDGcpfe/12224. */
//options_all:--cppcli
//type:fp
/****************************************************************************
*  Copyright (C) Microsoft Corp 2005.  All rights reserved.
*
*  Description:  Basic scenarios for calling members on naked constrained parameter.
*
*  Author: Ulzii Luvsanbat (BatuL)
*
*  Date created: 06/15/2005
*****************************************************************************/
using namespace System;

public interface class I
{
        int foo();
};

generic <class T, class U, class V>
where T:I
where U:T
where V:U
public ref struct GR
{
        T t;
        U u;
        V v;
        int bar1()
        {
                u = (U)(System::Activator::CreateInstance(U::typeid));
                return u->foo();
        }
        int bar2()
        {
                v = (V)(System::Activator::CreateInstance(V::typeid));
                return v->foo();
        }
};

generic <class T, class U, class V>
where T:I
where U:T
where V:U
public value struct GV
{
        T t;
        U u;
        V v;
        int bar1()
        {
                u = (U)(System::Activator::CreateInstance(U::typeid));
                return u->foo();
        }
        int bar2()
        {
                v = (V)(System::Activator::CreateInstance(V::typeid));
                return v->foo();
        }
};

public ref struct R : I
{
        virtual int foo()
        {
                return 2;
        }
};
