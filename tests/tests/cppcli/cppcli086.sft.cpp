/* Created on 08/01/11. */
/* GNATS entry EDGcpfe/11841. */
//options_all:--cppcli
//type:fn
generic <typename T> ref class A {};

int main()
{
	A<int*> av;
}
