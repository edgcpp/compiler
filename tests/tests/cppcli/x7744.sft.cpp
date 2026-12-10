//type:fn
//options_all:--cppcli -w
// EDGcpfe/12262
// VC10 allows binding a "tracking reference to handle to base" to a
//   "handle to derived".  Check cv-qual difference issues.
ref class B { };
ref class D : public B { };
class NB { };
class ND : public NB { };
int main() {
  D ^hd = gcnew D;
  const D ^hd2 = gcnew D;
  D ^const hd3 = gcnew D;
  const D ^const hd4 = gcnew D;
  B ^%r1 = hd;
  B ^%r2 = hd2;   // Error
  B ^%r3 = hd3;
  B ^%r4 = hd4;   // Error
  const B ^%r5 = hd;
  const B ^%r6 = hd2;
  const B ^%r7 = hd3;
  const B ^%r8 = hd4;
  B ^const %r9 = hd;
  B ^const %r10 = hd2;  // Error
  B ^const %r11 = hd3;
  B ^const %r12 = hd4;  // Error
  const B ^const %r13 = hd;
  const B ^const %r14 = hd2;
  const B ^const %r15 = hd3;
  const B ^const %r16 = hd4;
}
