//type:fp
//options_all:--cppcli
// Parameter arrays
void f(int, ... array<int> ^p);
int main() {
  f(1, 2, 3.5);
}

