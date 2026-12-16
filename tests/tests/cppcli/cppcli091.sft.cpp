/* Created on 08/01/11. */
/* GNATS entry EDGcpfe/11841. */
/* Changed to negative on 01/06/12. */
//options_all:--cppcli
//type:fn
generic <typename T> interface struct I {};
generic <typename T> value class V : I<T> {};

generic <typename T> ref class X : public I<V<T>^> {};

int main()
{
}