//type:fp
//options_all:--cppcli
// EDGcpfe/12137
// reinterpret_cast of pin_ptr to other pointer type allowed.
using namespace System;
value struct S {};
void f() {
  pin_ptr<S> s;
  unsigned char * p = reinterpret_cast<unsigned char *>(s);
}
