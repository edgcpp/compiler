/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
template <class T> void g(T t) { t(); }
generic <typename T> void f(T) {
	int xxx;
	g([&]() mutable {xxx++;});
}

int main()
{
	f(10);
}
