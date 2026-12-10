/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
generic <typename T> ref class A {
public:
	ref class B {};
	A<int>::B f(T t);
};

generic <typename T> A<int>::B A<T>::f(T t) {
	t->ToString();
}

