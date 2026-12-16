/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
ref class B {
public:
	void g();
};
generic <typename T> ref class A {
	void f(T t);
};

generic <typename T> where T: B void A<T>::f(T t) {
	t->g();
}

