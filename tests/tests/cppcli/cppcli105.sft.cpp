/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fn

ref class C {};

ref class D {};

generic <typename T> where T : C ref class A {};

int main()
{
	A<D^> ad;
}
