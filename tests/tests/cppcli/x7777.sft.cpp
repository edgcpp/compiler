//type:fp
//options_all:--cppcli
// EDGcpfe/12363
struct bad;
int __cdecl ret0();
int func(int (__cdecl*)());
bad func(int(__clrcall*)());
int main () {
  int i = func(&ret0);
}
