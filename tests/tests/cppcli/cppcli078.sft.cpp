/* Created on 07/20/11. */
/* GNATS entry EDGcpfe/11938. */
//options_all:--cppcli
//type:cn
ref struct D {
	generic <class U> where U : array<int> virtual void f() {}
};
