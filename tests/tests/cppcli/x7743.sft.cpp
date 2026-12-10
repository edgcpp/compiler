//type:fn
//options_all:--cppcli
// EDGcpfe/12262
// VC10 allows binding a "tracking reference to handle to base" to a
//   "handle to derived"
ref class B { };
ref class D : public B { };
class NB { };
class ND : public NB { };
int main() {
  D ^hd = gcnew D;
  B ^%r1 = hd;  // Okay
  B ^hb = gcnew B;
  D ^%r2 = hb;  // Error
  ND *pd = new ND;
  NB *&r3 = pd;  // Error
  NB *pb = new NB;
  ND *&r4 = pb;  // Error
}
