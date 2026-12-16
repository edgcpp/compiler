//type:fp
//options_all:--cppcli
// Parameter arrays
void f(... array<int> ^p);
int main() {
  array<int> ^h = nullptr;
  f(h);
}

