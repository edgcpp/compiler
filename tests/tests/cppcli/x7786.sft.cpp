//type:fp
//options_all:--cppcli 
//
// VSWhidbey:595541. Although the System.Array type doesn’t implement IEnumerable<T> in all cases, 
// the CLR does actually provide an implementation in the event that the array is not multi-dimensional.
// Compiler needs to know this fact and should not require the use of a safe_cast to assign a CLI array to an IEnumerable<T>.
//

using namespace System;

void f1(array<int>^ a)
{
	using namespace System::Collections;

	IEnumerable^ i1 = a;
	IEnumerator^ i2 = i1->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current);

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();

#ifndef _M_CEE_SAFE
	static_cast<array<int>^>(static_cast<IEnumerable^>(a));
#endif
	dynamic_cast<array<int>^>(static_cast<IEnumerable^>(a));
	safe_cast<array<int>^>(static_cast<IEnumerable^>(a));
}

void f2(array<int>^ a)
{
	using namespace System::Collections::Generic;

	IEnumerable<int>^ i1 = a;
	IEnumerator<int>^ i2 = i1->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current);

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();

#ifndef _M_CEE_SAFE
	static_cast<array<int>^>(static_cast<IEnumerable<int>^>(a));
#endif
	dynamic_cast<array<int>^>(static_cast<IEnumerable<int>^>(a));
	safe_cast<array<int>^>(static_cast<IEnumerable<int>^>(a));
}

void f3(array<int, 2>^ a)
{
	using namespace System::Collections;

	IEnumerable^ i1 = a;
	IEnumerator^ i2 = i1->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current);

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();
}

#ifdef NEGATIVE
void f4(array<int, 2>^ a)
{
	using namespace System::Collections::Generic;

	IEnumerable<int>^ i1 = a;					// Error
	IEnumerator<int>^ i2 = i2->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current);

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();
}
#endif

public interface class I
{
	String^ mf();
};

ref class R : I
{
public:
	R(int data)
		: m_data(data)
	{
	}

	virtual String^ mf()
	{
		return m_data.ToString();
	}

	virtual String^ ToString() override
	{
		return m_data.ToString();
	}

private:
	int m_data;
};

void f5(array<R^>^ a)
{
	using namespace System::Collections::Generic;

	IEnumerable<R^>^ i1 = a;
	IEnumerator<R^>^ i2 = i1->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current);

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();
}

void f6(array<R^>^ a)
{
	using namespace System::Collections::Generic;

	IEnumerable<I^>^ i1 = a;
	IEnumerator<I^>^ i2 = i1->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current->mf());

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();
}

void f7(array<R^>^ a)
{
	using namespace System::Collections::Generic;

	IEnumerable<Object^>^ i1 = a;
	IEnumerator<Object^>^ i2 = i1->GetEnumerator();
	String^ formatString = "{0}";
	bool fFirst = true;

	while (i2->MoveNext())
	{
		Console::Write(formatString, i2->Current);

		if (fFirst)
		{
			formatString = ", {0}";
			fFirst = false;
		}
	}

	Console::WriteLine();
}

int main()
{
	array<int>^		a1 = { 1, 2, 3 };
	array<int, 2>^	a2 = { { 1, 2, 3 }, { 4, 5, 6 } };
	array<R^>^ a3 = { gcnew R(1), gcnew R(2), gcnew R(3) };

	f1(a1);
	f2(a1);
	f3(a2);

#ifdef NEGATIVE
	f4(a2);
#endif 

	f5(a3);
	f6(a3);
	f7(a3);
	return 0;
}
