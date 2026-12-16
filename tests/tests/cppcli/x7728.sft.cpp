//type:fp
//options_all:--cppcli 
// EDGcpfe/12208
/*
 * Test to make sure that we follow the hierarchy as specified by the C++/CLI standard.
 * 1. Foreach Pattern.
 * 2. IEnumerable<T> Pattern.
 * 3. IEnumerable Pattern.
 * 
 * Generic class which derives from IEnumerable<T> and IEnumerable. Contains nested Enumerator class which derives from IEnumerator and 
 * Enumerator<T> which derives from IEnumerator<T>. It also contains a foreach pattern.
 * VSW:525837
 */

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
#define ASSERT(X, Y) if( (X) != (Y) ) { System::Console::WriteLine("Failed at line: {0}, Expected={1}, Received={2}", __LINE__, X, Y); Environment::Exit(1); }

generic<class T>
ref struct Tokens : Collections::IEnumerable,Collections::Generic::IEnumerable<T>
{
	array<String^> ^elements;
	static int result = 0;
	Tokens(String^ source, array<__wchar_t,1> ^delimiters)
	{
		elements = source->Split(delimiters);

	}

	ref struct TokenEnumerator : Collections::IEnumerator
	{
		private:
			int position;

		private:
			Tokens^ t;

		public:
			TokenEnumerator(Tokens^ t)
			{
				position = -1;
				this->t = t;
			}

		public:
			virtual bool MoveNext()
			{
				if (position < t->elements->Length - 1)
				{
					position++;
					return true;
				}
				else
				{
					return false;
				}
			}

		public:
			virtual void Reset()
			{
				position = -1;
			}

			// Declare the Current property required by IEnumerator:
			virtual property Object^ Current
			{
				Object^ get()
				{
					return t->elements[position];
				}
			}
	};

	generic<class T>
		ref struct GenericTokenEnumerator : Collections::Generic::IEnumerator<T>
		{
			private:
				int position;

			private:
				Tokens^ t;

			public:
				GenericTokenEnumerator(Tokens^ t)
				{
					position = -1;
					this->t = t;
				}

				// Declare the MoveNext method required by IEnumerator:
			public:
				virtual bool MoveNext()
				{
					if (position < t->elements->Length - 1)
					{
						position++;
						return true;
					}
					else
					{
						return false;
					}
				}

			public:
				virtual void Reset()
				{
					position = -1;
				}

				// Declare the Current property required by IEnumerator:
				virtual property T CurrentT
				{
					T get() = System::Collections::Generic::IEnumerator<T>::Current::get
					{
						return safe_cast<T>(t->elements[position]);
					}
				}

				virtual property Object^ Current
				{
					Object^ get()
					{
						return t->elements[position];
					}
				}
				~GenericTokenEnumerator()
				{

				}
		};
#ifdef FOREACH
	// Foreach collection
	virtual Collections::IEnumerator^ GetEnumerator()
	{
		Console::WriteLine("Calling Foreach pattern");
		Tokens<String^>::result = 1;
		return gcnew TokenEnumerator(this);
	}
#elif FOREACHGEN
	virtual Collections::Generic::IEnumerator<T>^ GetEnumerator()
	{
		Console::WriteLine("Calling Foreach Generic pattern");
		Tokens<String^>::result = 2;
		return gcnew GenericTokenEnumerator<T>(this);
	}
#endif

	// Explicit Override
	virtual Collections::IEnumerator^ FakeGetEnumerator() = Collections::IEnumerable::GetEnumerator
	{
		Console::WriteLine("Calling IEnumerable pattern");
		Tokens<String^>::result = 100;
		return gcnew TokenEnumerator(this);
	}   

	// Explicit Override
	virtual Collections::Generic::IEnumerator<T>^ FakeGetEnumerator1() = Collections::Generic::IEnumerable<T>::GetEnumerator
	{
		Console::WriteLine("Calling IEnumerable<T> pattern");
		Tokens<String^>::result = 3;
		return gcnew GenericTokenEnumerator<T>(this);
	}   
};

int main()
{
	Tokens<String^> ^f = gcnew Tokens<String^>("This is a well-done program.", gcnew array<__wchar_t> {' ','-'});
	for each (String^ item in f)
	{
		Console::WriteLine(item);
	}
	#ifdef FOREACH
		ASSERT(1,Tokens<String^>::result);
	#elif FOREACHGEN
		ASSERT(2,Tokens<String^>::result);
	#else
		ASSERT(3,Tokens<String^>::result);
	#endif

// Test R on stack.
// 
	Tokens<String^> f1("This is a well-done program.", gcnew array<__wchar_t> {' ','-'});
	for each (String^ item in f1)
	{
		Console::WriteLine(item);
	}
	#ifdef FOREACH
		ASSERT(1,Tokens<String^>::result);
	#elif FOREACHGEN
		ASSERT(2,Tokens<String^>::result);
	#else
		ASSERT(3,Tokens<String^>::result);
	#endif

	Console::WriteLine("Test passed");
	return 0;
}

