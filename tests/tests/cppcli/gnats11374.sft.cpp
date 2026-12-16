//type:fp
//options_all:--cppcli
//options::-DNEG;fn
using namespace cli;
ref class B {};
ref class D: B {};
void g(array <B^,10> ^b) {}
void gv(array <volatile B^,10> ^b) {}
void gu(array <B^> ^b) {}
void g1(array <B^,1> ^b) {}
void f() {
  array <D^,1> ^d1 = nullptr;
  array <D^,10> ^d = nullptr;
  array <volatile D^,10> ^dv = nullptr;
  array <D^> ^du = nullptr;
  g(d);
  gv(dv);
  gv(d);
  gu(du);
  g1(d1);
  g1(du);
  gu(d1);
#ifdef NEG
  g(dv);
  g(du);
  gu(d);
  g1(d);
#endif
}
