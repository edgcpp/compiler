/* Created on 07/29/11. */
//options_all:--cppcli
//type:fp
generic <typename T> ref class A {
	generic <typename U> where U : T ref class B;
};

generic <typename T> generic <typename U> where U : T ref class A<T>::B {};
