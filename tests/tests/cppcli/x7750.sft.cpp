//type:fp
//options_all:--cppcli
// for-each using previously-declared variable as iterator
// EDGcpfe/12142
struct A {
  int *begin();
  int *end();
};
int main() {
  A a;
  int i;
  for each (i in a) {
    int j = i;
  }
}
