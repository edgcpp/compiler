//type:fn
//options_all:--cppcli
/****************************************************************************
*  Copyright (C) Microsoft Corp 2003.  All rights reserved.
*
*  Description: Passing a generic parameter type should not satisfy tracking reference.
*
*  Author: Ulzii Luvsanbat (BatuL)
*
*  Date created: 11/24/2003
*****************************************************************************/

using namespace System;
//#include "helper.h"

public interface class I
{
	void foo();
};

void foo( I^% i )
{
}

generic <class T>
where T : I
public ref class GR {
public:
	
	T t;
	void foo()
	{
		::foo(t);
	}
};

int main() {
	int retval = 1;

	Console::WriteLine("Return Code: {0}", retval);
	return retval;
}

