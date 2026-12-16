//type:fp
//options_all:--cppcli
// EDGcpfe/12238
// Taking the address of an initonly field
using namespace System;
public value class CLASSNAME {
public:
  initonly static Char x = 'x';
  initonly static Char^ pX = x;
  static CLASSNAME() {
        interior_ptr<Char^ const> ippc = &CLASSNAME::pX;
  }
};
