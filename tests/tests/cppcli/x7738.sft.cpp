//type:fp
//options_all:--cppcli
// Param array matches in overload resolution
void f(... array<int> ^);
int f(int, ... array<int> ^);
int main() {
  int i = f(1, 2);
}

  
