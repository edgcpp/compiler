/* Created on 07/29/11. */
//options_all:--cppcli
//type:fn
generic <typename T> ref struct A {
	generic <typename U> where U : T ref class B;
};

generic <typename T> generic <typename U> where U : T ref class A<T>::B {};

ref class C {};

int main()
{
	A<C^> ac;
	A<C^>::B<int> acb;
}
