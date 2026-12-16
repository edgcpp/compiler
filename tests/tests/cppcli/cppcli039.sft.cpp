/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
generic <typename T, typename T2> ref class A {
public:
	ref class B {};
	A<int, T2>::B f(T t);
};

generic <typename T, typename T2> A<int, T2>::B A<T, T2>::f(T t) {
	t->ToString();
}

