//type:fp
//options_all:--cppcli
// EDGcpfe/12253
/*****************************************************************************
*  Copyright (C) Microsoft Corp 2000.  All rights reserved.
*
*  Run: cl /CLR names010.cpp
*
*  Description: Should see the inner1 methods and properties.
*               
*  Author: silviug
*
*  Date created: 7/15/2000
*
*****************************************************************************/

//# Expects: Success


using namespace System;


ref class enclose1
{
public:

        ref class inner1 {
        public:

        property Int32 No;


        property Object^ default[Int32]
        {
                        Object^ get(Int32 n) {return "testin'";};
        }

    };
        inner1^ p1;
};


ref class enclose2 : public enclose1
{
public:

        ref class inner2: public enclose1::inner1 {
        public:

                property String^ Strg;

        };
        property inner2^ Items
        {
                inner2^ get() {return p2;};
        }
        inner2^ p2;
};

int main()
{
        enclose2^ p = gcnew enclose2;
        p->p2 = gcnew enclose2::inner2;
        p->Items->No = 4;
        return p->Items->No - 4 + p->Items[4]->ToString()->CompareTo("testin'");
};
