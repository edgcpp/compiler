/* Created on 02/17/12. */
/* GNATS entry EDGcpfe/12618. */
//options_all:--cppcli
//type:cn
generic <typename T>
public interface class IFoo {
};

template <class T>
struct Base
{
};

template<typename T>
ref class
Foo :
public IFoo<T>,
public Base<T> 
{
};
