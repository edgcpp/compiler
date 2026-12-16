//type:fn
//options_all:--cppcli
// for-each using previously-declared variable as iterator
// EDGcpfe/12142
void f(int i) {
   array<int>^ x = {1, 2, 3};
   typedef int t;
   for each (t in x) {}
}
