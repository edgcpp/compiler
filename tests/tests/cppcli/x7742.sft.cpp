//type:fp
//options_all:--cppcli
// EDGcpfe/12262
// VC10 allows binding a "tracking reference to handle to base" to a
//   "handle to derived"
using namespace System;
generic <typename T>
ref class GenericClass {
public:
  GenericClass( T % t );
} ;
void wmain() {
  IndexOutOfRangeException ^ e = gcnew IndexOutOfRangeException() ;
  GenericClass<Exception ^> gcr( e );
}
