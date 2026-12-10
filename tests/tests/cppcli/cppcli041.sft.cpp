/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
generic <typename T> ref class A {
	void f(T t);
};

generic <typename T> void A<System::Object^>::f(T t) {
	t->ToString();
}

