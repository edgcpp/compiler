/* Created on 09/15/11. */
/* GNATS entry EDGcpfe/12157. */
//options_all:--cppcli
//type:fp
generic <typename T> ref class A {
public:
	static int i;
};

generic <typename T> int f(T) {
	return A<T>::i;
}
