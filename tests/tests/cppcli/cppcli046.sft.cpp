/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
//remark:constraint checking
// Changed to positive on 2011-11-17
ref class B {
public:
	void g();
};
generic <typename T> where T : B ref class A {
	void f(T t);
};

generic <typename T> void A<T>::f(T t) {
	t->g();
}

