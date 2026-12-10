/* Created on 12/19/11. */
/* GNATS entry EDGcpfe/12224. */
//options_all:--cppcli
//type:fp
/****************************************************************************
*  Copyright (C) Microsoft Corp 2005.  All rights reserved.
*
*  Description:  Basic scenarios for multiple naked constraints per generic parameter.
*
*  Author: Ulzii Luvsanbat (BatuL)
*
*  Date created: 06/15/2005
*****************************************************************************/
using namespace System;

generic <class T1, class T2, class T3, class T4, class T5>
where T1: T2, T3, T4, T5
public ref struct GR
{
        generic <class U1, class U2, class U3, class U4, class U5>
        where U1:T1, U2, U3, U4, U5
        int foo( T1 t, U1 u )
        {
                return 0;
        }
};

generic <class T1, class T2, class T3, class T4, class T5>
where T1: T2, T3, T4, T5
public value struct GV
{
        generic <class U1, class U2, class U3, class U4, class U5>
        where U1:T1, U2, U3, U4, U5
        int foo( T1 t, U1 u )
        {
                return 0;
        }
};

public ref class R1
{
};
public ref class R2: R1
{
};
public ref class R3: R2
{
};
public ref class R4: R3
{
};
public ref class R5: R4
{
};
