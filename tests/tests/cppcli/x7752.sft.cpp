//type:fn
//options_all:--cppcli
// for-each using previously-declared variable as iterator
// EDGcpfe/12142
int main() {
  int a[5];
  for each (auto ? in a) {}
}
