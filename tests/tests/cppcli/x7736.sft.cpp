//type:fp
//options_all:--cppcli
// Param array matches in overload resolution
void f(int, ...);
int f(... array<int> ^);
int main() {
  int i = f(0, 0);
}
