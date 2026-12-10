//type:fp
//options_all:--cppcli
// Parameter arrays
void f(...);
void f(... array<int> ^p);
int main() {
  f();  // VC picks ellipsis case
}

