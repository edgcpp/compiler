/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
//remark:checking of generic method bodies
generic <typename T, typename T2> ref class A {
public:
	ref class B {};
	A<int, T2>^ f(T t);
};

generic <typename T, typename T2> A<int, T2>^ A<T, T2>::f(T t) {
	return gcnew(A<int,T2>);
}

