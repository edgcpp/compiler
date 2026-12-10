/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
//remark:checking of generic method bodies
generic <typename T> ref class A {
	void f(T t);
};

generic <typename T> void A<T>::f(T t) {
	t->ToString();
}

