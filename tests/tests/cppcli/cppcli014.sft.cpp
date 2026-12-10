/* Created on 04/21/11. */
/* GNATS entry EDGcpfe/11357. */
//options_all:--cppcli
//type:cn
template <class T> struct A {
	int	i;
};
void f()
{
	int	A<int>::*	pmi;
	int	::A<int>::*	pmi2;

	pmi = pmi2;
}
