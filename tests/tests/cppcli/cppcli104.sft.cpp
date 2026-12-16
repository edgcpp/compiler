/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fp

ref class C {};

ref class D : C {};

generic <typename T> where T : C ref class A {};

int main()
{
	A<C^> ac;
	A<D^> ad;
}
