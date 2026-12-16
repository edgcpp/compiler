/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
//remark:constraint checking
generic <typename T> where T: ref class ref class A;

int main()
{
	A<int>^ a;
}

generic <typename T> where T : ref class ref class A {};
