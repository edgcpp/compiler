//type:fn
//options_all:--cppcli
// gcnew
int main() {
  int n = 2;
  array<int, 2> ^h = gcnew array<int, 2>(n, 2){{1, 2, 3}, {4, 5, 6}};
}
