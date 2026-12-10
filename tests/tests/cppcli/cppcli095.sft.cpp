/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fp

generic <typename T> where T: value class ref class A {};

generic <typename T, typename U> where T: value class where U: T ref class B {
	A<T> at;
	A<U> au;
};

int main()
{
}
