/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
template <class T> void f(T) {}

generic <typename T> ref class A {
	T t;
};
generic <typename T> void g(T) {
	T t;
	//f(t);
}

ref struct X {
	X(int){}
};

int main()
{
	A<X^>^ ax = gcnew A<X^>;
}


