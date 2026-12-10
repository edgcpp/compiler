//remark:C++/CLI calling conventions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be
//require:CPPCLI_ENABLING_POSSIBLE 1

/* calling convention of the explicit instantiation must match the template or else there is a error 
 even if it is correct */
extern "C" int printf(char const*, ...);



// CASE #1: explicit instantiation of a global function:

template< class T >
void  f ( T arg )
{
	printf ( "f: %s\n", __FUNCSIG__ );
}

// No explicit calling convention here can be mentioned that is different from the original
template
void __clrcall f< System::String^ > ( System::String^ arg );

template< class T >
void  f2 ( T arg )
{
	printf ( "f2: %s\n", __FUNCSIG__ );
}

template
void __cdecl f2< System::String^ > ( System::String^ arg );


// CASE #2: explicit instantiation of a member function:

struct S1 
{
	template<class T>
	static  void __clrcall f (T arg) 
	{
		printf ( "S1::f : %s\n", __FUNCSIG__ );
	}
};

//Explicit calling convention here

template
void __clrcall S1::f<System::String^> (System::String^ arg); 

struct S2
{
	template<class T>
	static  void __clrcall f (T arg) 
	{
		printf ( "S2::f : %s\n", __FUNCSIG__ );
	}
};


template
void __cdecl S2::f<System::String^> (System::String^ arg); 

int main ()
{
        f(1);
	f< System::String^ > ( "" );
	S1::f<System::String^> ("");
        S2::f<System::String^> ("");
}

