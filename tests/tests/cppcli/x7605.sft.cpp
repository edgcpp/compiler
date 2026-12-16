//type:fp
//options_all:--cppcli
// EDGcpfe/12009
using namespace System;
value class MyValue {};
void f( Object^ pObj) {
  MyValue val;
  MyValue^ pval = dynamic_cast<MyValue^>( pObj );
  val = *pval;
}
