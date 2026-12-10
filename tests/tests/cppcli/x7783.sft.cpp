//type:fp
//options_all:--cppcli 
// From Microsoft meopts_newsyntax_misc_reference.001_001.C
//
// problem with the LHS being a reference
//

using namespace System;

ref class A {
public:
	A(int n): m_n(n) {}
	static bool operator !=(const A^ a1, const A^ a2) {Console::WriteLine("in const op"); return (a1->m_n != a2->m_n);}
	static bool operator !=(const A^ a1, A^ % a2) {Console::WriteLine("in const % op"); return (a1->m_n != a2->m_n);}
	static bool operator !=(A^% a1, const A^ a2) {Console::WriteLine("in % const op");return (a1->m_n != a2->m_n);}
	static bool operator !=(A^% a1, A^% a2) {Console::WriteLine("in % % op");return (a1->m_n != a2->m_n);}
	static A^ operator +( const A^ a1, const A^ a2) {Console::WriteLine("in + op");return gcnew A(a1->m_n + a2->m_n);}
	int m_n;
};


int main() {
	A^ a1 = gcnew A(11);
	A^ a2 = gcnew A(3);
	A^ a3 = gcnew A(8);
	if((a2+a3) != a1)
		Console::WriteLine(" bad different");
	
	if(a2 != a1)
		Console::WriteLine(" good different");

	return 0;
}
