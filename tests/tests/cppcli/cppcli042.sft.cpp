/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
//remark:checking of generic method bodies
ref class A {
	int i;
public:
	A() { i = 1; }
	static A^ operator+(A^ a1,A^ a2) {
		A^ a = gcnew(A);
		a->i = a1->i + a2->i;
		return a;
	}
};

generic <typename T> ref class C {};

generic <typename T> where T : A ref class X {
public:
	static void f(T t1, T t2) {
		C<T> c;
		t1 + t2;
	}
};

ref class B : public A {};

int main()
{
	B^ b1 = gcnew(B);
	B^ b2 = gcnew(B);
	X<B^>::f(b1, b2);
}
