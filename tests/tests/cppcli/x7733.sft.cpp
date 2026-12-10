//type:fp
//options_all:--cppcli
// EDGcpfe/12306
// Param array matches in overload resolution
extern "C" int printf(const char *, ...);
void *f() { printf("1\n"); return 0; }
int f(...array<int> ^p) {  printf("2\n"); return 0; }
int main() {
  void * x = f();  // VC10 prints "1"
}

