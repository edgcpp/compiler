/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fn

generic <typename T> where T: gcnew() ref class A {};

ref struct X {
	virtual void f() = 0;
};

int main()
{
	A<X^> ai;
}
