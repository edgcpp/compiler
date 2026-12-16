/* Created on 11/18/11. */
/* GNATS entry EDGcpfe/12452. */
//options_all:--cppcli
//type:fn
struct A {
	static int i;
	typedef char B;
};

int main()
{
	A.B ab;
	return A.i;
}
