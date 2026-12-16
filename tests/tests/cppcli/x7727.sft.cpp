//type:fp
//options_all:--cppcli
// Boxing to enum is a promotion
extern "C" int printf(const char *, ...);
enum class E { e1 };
void f(int) { printf("0\n"); }
int f(E ^) { printf("1\n"); return 0; }
int main() {
  int i = f(E::e1);
}
