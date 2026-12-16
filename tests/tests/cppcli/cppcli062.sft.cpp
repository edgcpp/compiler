/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
interface class A {
};

ref class B : public A {
public:
	virtual void f() new {}
};

int main()
{
	B^ b = gcnew(B);
	b->f();
}
