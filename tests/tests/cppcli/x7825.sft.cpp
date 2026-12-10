//type:fn
//options_all:--cppcli 
/*****************************************************************************
 *  Copyright (C) Microsoft Corp 2003.  All rights reserved.
 *
 *  Run: cl /clr test.cpp /DINCMODE
 *
 *  Description: We should give an error when doing safe_cast TO or FROM T
 *               and we know that T is a value type and we are casting to a ref type
 *
 *  Author: Alvin Chardon ( alvinc )
 *
 *  Date created: 12/15/2003 1:27:37 PM
 *
 *****************************************************************************/
interface class I1
{
};

value class V1 : I1
{
};

value class V2
{
};

ref class R1
{
};

generic <typename V>
where V : value class
void f(V v)
{
	V1 ^v1 = gcnew V1();
	V2 ^v2 = gcnew V2();
	I1^ i1 = gcnew V1();
	R1^ r1 = gcnew R1();

	safe_cast<V>(v1); // ok
	safe_cast<V>(v2); // ok
	safe_cast<V>(i1); // ok
	safe_cast<V>(r1); // error, we know V is a value type

	safe_cast<V1>(v); // ok
	safe_cast<V2>(v); // ok
	safe_cast<V1^>(v); // ok
	safe_cast<V2^>(v); // ok
	safe_cast<I1^>(v); // ok
	safe_cast<R1^>(v); // error, we know V is a value type
}
