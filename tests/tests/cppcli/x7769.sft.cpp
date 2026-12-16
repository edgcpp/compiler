//type:fp
//options_all:--cppcli
// EDGcpfe/12189
/*****************************************************************************
*  Copyright (C) Microsoft Corp 2004.  All rights reserved.
*
*  Description: Members inside ref classes, value classes, and assemblies that are inaccessible
*              should be invisible in an expression context, thus they should not be considered in the candidate overload set. VSW:301076
*
*  Author: Ulzii Luvsanbat (BatuL)
*
*  Date created: 10/4/2004
*
*****************************************************************************/
using namespace System;

public ref class R
{
#ifdef NEGATIVE
public:
#endif

        int F(Object^ o, String^ s)
        {
                Console::WriteLine("#1");
                return 1;
        }

public:

        int F(String^ s, Object^ o)
        {
                Console::WriteLine("#2");
                return 2;
        }
};

int main()
{
        int retval = 0;

        R^ r = gcnew R;
        String^ s1 = "ABC";
        String^ s2 = "XYZ";
        retval += r->F(s1, s2) - 2;

        Console::WriteLine("Return Code: {0}", retval);
        return retval;
}
