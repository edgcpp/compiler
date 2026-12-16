/* Created on 09/14/11. */
/* GNATS entry EDGcpfe/11910. */
//options_all:--cppcli
//type:fp
template<class T> interface struct X {};
ref struct B {
protected:
  interface struct N {};
};
ref struct D: B, X<B::N^> {};
