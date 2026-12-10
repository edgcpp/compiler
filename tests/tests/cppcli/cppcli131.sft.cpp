/* Created on 09/12/11. */
/* GNATS entry EDGcpfe/12057. */
//options_all:--cppcli
//type:fp
using namespace System;
public ref class Container {
public:
        array<Int32 ^> ^array_bclboxval;
};

int main() {
  Container ^pC = gcnew Container();
#define INTERIOR_PTR(type) interior_ptr<type>
  INTERIOR_PTR(Int32 ^) ippi1 = &(pC->array_bclboxval[0]);
  INTERIOR_PTR(Int32 ^) ippi2 = &(pC->array_bclboxval[1]);
  return 0;
}
