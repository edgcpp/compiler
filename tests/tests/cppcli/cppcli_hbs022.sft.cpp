/* Created on 07/21/11. */
/* GNATS entry EDGcpfe/11941. */
//options_all:--cppcli
//type:fp
interface class I {
	void f();
	static void f(int);
};

int main()
{
	I^ i;
	i->f();
}
