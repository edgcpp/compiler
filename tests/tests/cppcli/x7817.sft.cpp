//type:fn
//options_all:--cppcli
// EDGcpfe/12334
#define CAST safe_cast
#define CONSTRAINT where T : I, R
/*****************************************************************************
*  Copyright (C) Microsoft Corp 2003.  All rights reserved.
*
*  Run: cl /clr test.cpp
*
*  Description: Explicit conversions should compile when the compiler cannot tell
*               using constraints that the cast will always fail.
*               Conversions using safe_cast should always compile unless the compiler
*               can prove that there is not a case where the conversion will work.
*               Coversions using dynamic_cast should compile unless the compiler can prove
*               that the TO type is a value type or the FROM expression is not pointer or reference
*
*  Author: Alvin Chardon ( alvinc )
*
*  Date created: 12/15/2003 1:27:37 PM
*
*****************************************************************************/
public enum class E
{
        one
};

public interface class I
{
        int f();
};

public ref class R : I
{
public:
        R()
        {
        }

        virtual int f()
        {
                return 1;
        }
};

public value class V
{
public:
        virtual int f()
        {
                return 0;
        }
};

using namespace System;

generic <typename T>
        CONSTRAINT
public ref class TestCreator
{
public:
        T t;
        I ^hi;
        V^ bv;
        R^ hr;
        V v;
        E e;
        E^ be;

        TestCreator() : hi(gcnew R()), bv(v), be(e), hr(gcnew R())
        {
        }

        void Test()
        {
                t = CAST<T>(v); // will not compile with dynamic_cast
                t = CAST<T>(bv);
                t = CAST<T>(e); // will not compile with dynamic_cast
                t = CAST<T>(be);
                t = CAST<T>(hr);
                t = CAST<T>(hi);
        }

};
