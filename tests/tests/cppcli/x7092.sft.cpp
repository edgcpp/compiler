//type:cn
//options_all:--cppcli
ref struct A { int i; };
int main() {
  A ^h = nullptr;
  if (h) {}
  h ? h : h;
  bool b = h;
}
