/* Created on 12/19/11. */
/* GNATS entry EDGcpfe/12224. */
//options_all:--cppcli
//type:fp
/****************************************************************************
*  Copyright (C) Microsoft Corp 2005.  All rights reserved.
*
*  Description:  Basic scenarios for mixed naked and non-naked constraints per generic parameter.
*
*  Author: Ulzii Luvsanbat (BatuL)
*
*  Date created: 06/15/2005
*****************************************************************************/
using namespace System;

generic <class T>
public interface class GI
{
        int foo( T t );
};

generic <class T, class U>
where T:U, GI<T>
public ref struct GR: public GI<T>
{
        virtual int foo( T t )
        {
                return 0;
        }

        generic <class V>
        where V:T, GR<T, T>
        ref struct GRR
        {
        };
};

generic <class T, class U>
where U:T, GI<U>
public value struct GV: public GI<U>
{
        virtual int foo( U u )
        {
                return 0;
        }

        generic <class V>
        where V:GR<U, U>, U
        ref struct GRR
        {
        };
};
