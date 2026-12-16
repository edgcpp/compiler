//type:fp
//options_all:--cppcli
// EDGcpfe/12172
using namespace System;
class N {
  public:
    N(...array<N *> ^array_n) {}
    N() {}
};
void f() {
  N * pN2 = new N(new N());
}
