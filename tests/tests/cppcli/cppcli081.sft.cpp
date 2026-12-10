/* Created on 07/29/11. */
//options_all:--cppcli
//type:fn
ref class X {};
generic <typename T> where T : X ref class A {
	generic <typename U> where U : T ref class B;
};

generic <typename T> generic <typename U> where T : X where U : T ref class A<T>::B {};
