//type:fp
//options_all:--cppcli
// EDGcpfe/12363
// Reduced from transitions_doublethunking_DTep_2_001.C:
struct bad;
int __cdecl ret0();
bad func(void*);
int func(int(__clrcall*)());
int main () {
  int i = func(&ret0);
}
