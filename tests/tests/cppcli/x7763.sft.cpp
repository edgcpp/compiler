//type:fp
//options_all:--cppcli
// EDGcpfe/12351
// Allow adding __clrcall on pointer conversion from function
void f() {}
void __cdecl g();
extern "C" void h();
int main() {
  void (__clrcall *pf)() = f;
  pf = g;
  pf = h;
}
