//type:fp
//options_all:--cppcli
/****************************************************************************
*  Copyright (C) Microsoft Corp 2004.  All rights reserved.
*
*  Description:  If there are identifiers and types names 'in', for each should work.
*
*  Author: Ulzii Luvsanbat (BatuL)
*
*  Date created: 4/5/2004
*****************************************************************************/
using namespace System;


public ref class in
{
public:

        static const array<in^>^ m_in = gcnew array<in^>(10);
};

public value struct S
{
        int in;
};

public ref class R
{
public:
        ref class in
        {
        public:
                static const array<in^>^ m_in = gcnew array<in^>(10);
        };
};

int main()
{
        int retval = 0;
        array<in^>^ arr1 = gcnew array<in^>(10);
        array<R::in^>^ arr2 = gcnew array<R::in^>(10);

        for each( in^ a in arr1 )
        {
        }
        for each( in^ a in in::m_in )
        {
        }
        for each( R::in^ in in arr2 )
        {
        }
        for each( R::in^ in in R::in::m_in )
        {
        }

        Console::WriteLine("Return Code: {0}", retval );
        return retval;
}
