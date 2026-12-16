/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
generic <typename T> where T : gcnew() void f(T) {
	T t;
}

int main()
{
	f(1);
}
