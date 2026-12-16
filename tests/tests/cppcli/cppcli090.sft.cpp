/* Created on 08/01/11. */
/* GNATS entry EDGcpfe/11841. */
//options_all:--cppcli
//type:fn
generic <typename T> value class V {};
generic <typename T> interface class I {};

generic <typename T> ref class X : public I<V<T>^> {};

int main()
{
}
