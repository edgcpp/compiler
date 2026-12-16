//type:fp
//options_all:--cppcli --parse -tused
// CLI array subscripting, dependent case
template <class T> void f(T p) {
  p[1, 2, 3 ] = 1;
}
int main() {
  array<int, 3> ^h = nullptr;
  f(h);
}


