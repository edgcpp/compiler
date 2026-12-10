/* Created on 11/17/11. */
/* GNATS entry EDGcpfe/12219. */
//options_all:--cppcli
//type:fp
using namespace System;

generic <class T1, class U1>
where T1 : System::Array
public ref struct G1
{
        generic < typename T2>
        where T2 : System::Array
        int TestCasts(T2 t2);
};

generic <class T1, class U1>
generic < typename T2>
where T2 : System::Array
int G1<T1, U1>::TestCasts(T2 t2)
{
  return 0;
}
