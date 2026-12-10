//type:fp
//options_all:--cppcli
/*****************************************************************************
 *  Copyright (C) Microsoft Corp 2003.  All rights reserved.
 *
 *  Run: cl /clr overloading002.cpp
 *
 *  Dependencies: New MV^2 Syntax
 *
 *  Description: Make sure that overload resolution picks conversion to the 
 *				 closest base class : Value classes
 *
 *  Author: Alvin Chardon ( alvinc )
 *
 *  Date created: 3/7/2003 4:50:34 PM
 *
 *****************************************************************************/
//# Expects: Success

using namespace System;
// Class qualifiers
#define SYNTAX_GCCLASS ref class
#define SYNTAX_GCSTRUCT ref struct
#define SYNTAX_VALUECLASS value class
#define SYNTAX_VALUESTRUCT value struct
#define SYNTAX_GCITF interface class

#define SYNTAX_GC __gc
#define SYNTAX_VALUE __value

// Pointers and handles
#define HANDLE ^
#define INTPTR(TYPE, var) interior_ptr<TYPE> var
#define NATPTR *

// Derefencing
#define DEREF *
#define IDEREF *
#define NDEREF *

// References
#define NATREF &
#define MANREF %

// Address of
#define ADDOF &
#define NOGC 

// Test classes
SYNTAX_GCITF VBase
{
};

SYNTAX_GCITF VDerived : public VBase
{
};

SYNTAX_VALUECLASS VMoreDerived : public VDerived
{
};

// Test Functions
Int32 test2(...array<Object^> ^arr)
{
	return 0;
}

Int32 test2(...array<VBase^> ^arr)
{
	return 1;
}

Int32 test2(...array<VDerived^> ^arr)
{
	return 2;
}

int main()
{
// Return value
	int nret = 0;
// Test
	// Value Classes
	VBase ^pVB;
	VDerived ^pVD;
	VMoreDerived vm = VMoreDerived();
	// Call test with array of Base^
	nret += 1 - test2(pVB, pVD, vm);
	nret += 1 - test2(pVD, pVB);	
	nret += 1 - test2((VDerived^)vm, pVB);	
	nret += 1 - test2(pVB, pVD, (VMoreDerived^)vm);
	nret += 1 - test2(nullptr, pVB, (VMoreDerived^)vm);
	nret += 1 - test2(dynamic_cast<VBase^>(pVD), static_cast<VBase^>(vm));
	// Call test with array of Derived^
	nret += 2 - test2(pVD, vm);			
	nret += 2 - test2(gcnew array<VDerived^>{nullptr, vm, pVD, static_cast<VDerived^>(vm)});
	nret += 2 - test2(nullptr, VMoreDerived());
	nret += 2 - test2(nullptr, nullptr, static_cast<VDerived^>(VMoreDerived()));
	// Call test with array of Object^
	nret += test2(3, pVB, pVD, vm);
	nret += test2(0);
	nret += test2(0, pVB, (VMoreDerived^)vm);
	nret += test2(pVB, pVD, (Object^)vm);

// Print return value
	Console::WriteLine("Return Value:{0}", nret);
	return nret;
}
