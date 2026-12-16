/* Created on 08/18/11. */
/* GNATS entry EDGcpfe/11993. */
//type:fn
generic <class T>
ref class Foo;
 
template <class T>
class Foo
{
  T m_i;
};
 
int main()
{
  Foo<int> f;
  f.m_i = 5;
}
