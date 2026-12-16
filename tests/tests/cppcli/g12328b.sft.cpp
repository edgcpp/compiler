//remark:Out of class member function declaration and overload sets
//type:fn
//options_all:--cppcli 

/*****************************************************************************
 *  Copyright (C) Microsoft Corp 2003.  All rights reserved.
 *
 *  Run: cl /clr attributes003_lib.cpp
 *
 *  Dependencies: New MV^2 Syntax
 *
 *  Description: Contains the attribute classes that are going to be tested with
 *				 ParamArray function arguments.
 *				 Test verifies ParamArray is compatible with other attributes:
 *				 User Defined Custom Atributes
 *
 *  Author: Alvin Chardon ( alvinc )
 *
 *  Date created: 4/8/2003 4:03:03 PM
 *
 *****************************************************************************/
//# Expects: Success

using namespace System;
using namespace System::Reflection;

#define ASSERT(x1, x2)(TEST::assert(x1, x2, __LINE__))


// Assert test class
public ref class TEST
{
public:
	static int assert(int nresult, int nexpected, int nline)
	{
		if(nresult != nexpected)
		{
			Console::WriteLine("Test failed: Line {0}, Expected {1}, Result {2}", nline, nexpected, nresult);
			return 1;
		}
		else 
			return 0;
	}
	static int assert(bool nresult, bool nexpected, int nline)
	{
		if(nresult != nexpected)
		{
			Console::WriteLine("Test failed: Line {0}, Expected {1}, Result {2}", nline, nexpected, nresult);
			return 1;
		}
		else 
			return 0;
	}
};

// Attribute class that can be applied to a parameter
[AttributeUsage(AttributeTargets::Parameter)]
public ref class AttrForParams : public Attribute
{
public:
	AttrForParams(...array<Int32> ^arr) : i1(arr[0]), i2(arr[1]), i3(arr[2])
	{
		Console::WriteLine("Attribute Class Constructor: AttrForParams(...array<Int32> ^arr)");
		Console::WriteLine("ParamArray Length: {0}\nElements:", arr->Length);
		for(int i = 0; i < arr->Length; ++i)
			Console::WriteLine("arr[{0}]: {1}", i, arr[i]);
		Console::WriteLine("Attribute public members:\ni1: {0}\ni2: {1}", i1, i2);
	}
	Int32 i1;
	Int32 i2;
	Int32 i3;
};

// Test classes
#ifdef VALUE_CONTAINER
public value class Test // class will be run as a value and gc
#elif REF_CONTAINER
public ref class Test // class will be run as a value and gc
#endif
{
public:
	// Function that return the attributes on the array for given method
	static array<Attribute^> ^getAttributes(String^ methodName)
	{
		// Get the parameter info
		Type^ _class = Test::typeid;
		MethodInfo^ method = _class->GetMethod(methodName);
		array<ParameterInfo^>^ params = method->GetParameters(); // One parameter: the array
		array<Attribute^> ^attribs = Attribute::GetCustomAttributes(params[0]);
		Console::WriteLine("Attributes for {0}'s parameter: {1}", methodName, params[0]->ToString());
		for(int i = 0; i < attribs->Length; ++i)
		{
			Console::WriteLine("Attribute#{0}: {1}", i + 1, attribs[i]->ToString());
		}
		return attribs;
	}
	static int test1([ParamArray, AttrForParams(1024*1024, 1024, 1)]array<Object^> ^arr)
	{
		int nresult = 0;
		// Get the parameter info
		Console::WriteLine("");
		array<Attribute^> ^attribs = getAttributes("test1");
		// Test: we have to loop to get the position of the custom attribute since the runtime
		//			does not guarantee where the attribute will land on the array.
		int nCustomAttribIndex = 0;
		for(int i = 0; i < attribs->Length; ++i)
		{
			if(attribs[i]->GetType()->Equals(AttrForParams::typeid))
			{
				// Save index
				nCustomAttribIndex = i;
				nresult += 1;
			}
			if(attribs[i]->GetType()->Equals(ParamArrayAttribute::typeid)) nresult -=1;
		}
		ASSERT(nresult, 0); // verify both attributes were found
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i1, 1024*1024);
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i2, 1024);
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i3, 1);
		// Verify correct parameters were passed to the function
		for(int i = 0; i < arr->Length; ++i)
		{
			nresult += ASSERT(arr[i]->Equals(i + 1), true);
		}
		return nresult;
	}
	static int test2([AttrForParams(-1024*1024, -1024, 1*0+2), ParamArray]array<Int32^> ^arr)
	{
		int nresult = 0;
		array<Attribute^> ^attribs = getAttributes("test2");
		// Test: we have to loop to get the position of the custom attribute since the runtime
		//			does not guarantee where the attribute will land on the array.
		int nCustomAttribIndex = 0;
		for(int i = 0; i < attribs->Length; ++i)
		{
			if(attribs[i]->GetType()->Equals(AttrForParams::typeid))
			{
				// Save index
				nCustomAttribIndex = i;
				nresult += 1;
			}
			if(attribs[i]->GetType()->Equals(ParamArrayAttribute::typeid)) nresult -=1;
		}
		ASSERT(nresult, 0); // verify both attributes were found
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i1, -1024*1024);
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i2, -1024);
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i3, 2);
		// Verify the correct parameters were passed to the function
		for(int i = 0; i < arr->Length; ++i)
		{
			nresult += ASSERT(*arr[i], 0 - i - 1);
		}
		return nresult;
	}
	static int test3([AttrForParams(0xFFFFFFFF, 0xFF, 0x01), ParamArray]array<Int32> ^arr)
	{
		int nresult = 0;
		array<Attribute^> ^attribs = getAttributes("test3");
		// Test: we have to loop to get the position of the custom attribute since the runtime
		//			does not guarantee where the attribute will land on the array.
		int nCustomAttribIndex = 0;
		for(int i = 0; i < attribs->Length; ++i)
		{
			if(attribs[i]->GetType()->Equals(AttrForParams::typeid))
			{
				// Save index
				nCustomAttribIndex = i;
				nresult += 1;
			}
			if(attribs[i]->GetType()->Equals(ParamArrayAttribute::typeid)) nresult -=1;
		}
		ASSERT(nresult, 0); // verify both attributes were found
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i1, 0xFFFFFFFF);
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i2, 0xFF);
		nresult += ASSERT(safe_cast<AttrForParams^>(attribs[nCustomAttribIndex])->i3, 1);
		// Verify the ParamArray was correctly created
		nresult += ASSERT(arr->Length, 0);
		return nresult;
	}
};

