/* Created on 08/01/11. */
/* GNATS entry EDGcpfe/11841. */
//options_all:--cppcli
//type:fp
generic <typename T> where T: ref class ref class A {};

ref class R {};

int main()
{
	typedef R^ RR;
	A<RR> av;
}
