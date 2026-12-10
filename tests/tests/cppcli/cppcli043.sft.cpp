/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
ref class X {
	typedef int Y;
};
generic <typename T> where T: X ref class A {
	T::Y f(T t);
};

generic <typename T> T::Y A<T>::f(T t) {
	t->ToString();
}

