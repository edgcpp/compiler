//type:fn
//options_all:--cppcli
// EDGcpfe/12492
/*****************************************************************************
*  Copyright (C) Microsoft Corp 1999.  All rights reserved.
*
*  Run: cl /CLR mptr_arithmetic02.cpp
*
*  Description: COM+: return a unmanaged array as pointer via property
*                
*  Author: Daigoh
*
*  Date created: 08/18/2001
*
*****************************************************************************/

//# Expects: error: (28).*C2440*
//# Expects: error: (32).*C2440*


using namespace System;

 ref class A{
public:
	int Ary [10];
	
property int* AryPtr
{
	int *get()
	{
		return Ary;
	}
	void set(int * it)
	{
		Ary = it;
	}
} 
};

int main(){
	A ^ a = gcnew A();
	a->Ary[0] = 10;

	int * pI = a->AryPtr;

	if(*pI == a->AryPtr[0])
        return 0;
	else
		return 1;
}
