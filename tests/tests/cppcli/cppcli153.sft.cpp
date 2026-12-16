/* Created on 11/21/11. */
/* GNATS entry EDGcpfe/12225. */
//options_all:--cppcli
//type:fp
generic <class T>
where T : gcnew()
public ref class Base
{
};
public ref class Derived : Base<Derived^>
{
};
