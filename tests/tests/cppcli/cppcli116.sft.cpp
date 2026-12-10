/* Created on 08/20/11. */
/* GNATS entry EDGcpfe/11961. */
//options_all:--cppcli
//type:fn
template <class T> struct A {};
generic <class T> ref class B {
public:
        void foo(A<B<T>> a);
};
