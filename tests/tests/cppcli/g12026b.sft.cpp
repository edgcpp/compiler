//remark:C++/CLI and anonymous unions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

#line 1 "creation_unions_restriction001_001.C"






using namespace System;
#line 1 "def.h"













 

using namespace System;

public interface struct I
{
	
};

public interface struct J
{
};

public ref class R : public I
{
public:
	R()
	{
		Console::WriteLine("R()");
		++ncount;
	}
	void ChangeToRPercentCopyConsLater(R ^% rhs) 
	{
		Console::WriteLine("void ChangeToRPercentCopyConsLater(R ^% rhs) // R(R %rhs)");
		++ncount;
	}
	~R()
	{
		Console::WriteLine("~R()");
		--ncount;
		
	}
protected:
	void ChangeToRFinalizerLater() 
	{
		Console::WriteLine("void ChangeToRFinalizerLater() // !R()");
		--ncount;
	}
public:
	int test;
	static int ncount = 0;
};

public value class V : public J
{
public:
	V(int i) : test(i)
	{
		Console::WriteLine("V(int i) : test(i)");
		++ncount;
	}
public:
	int test;
	static int ncount = 0;
};

public enum struct E
{
	zero,
	one,
	two
};
#line 9 "creation_unions_restriction001_001.C"

generic<class T>
where T : System::Object
ref struct T1
{
	value struct T3
	{
	public:
		union {R^ hr;};  
	};
};


template<typename T>
value struct T2
{
	ref class T4
	{
	public:
		union SomeUnion {R^ hr;};  
	};
};




































