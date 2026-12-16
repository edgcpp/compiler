//type:fp
//options_all:--cppcli
// for-each using previously-declared variable as iterator
// EDGcpfe/12142
int main() {
  array<int> ^h = {1, 2, 3};
  int i;
  for each (i in h) {
    int j = i;
  }
}
