//type:fp
//options_all:--cppcli
// CLI array subscripting
struct A {
  operator int *();
};
int main() {
  A a;
  a[1] = 1;
}


