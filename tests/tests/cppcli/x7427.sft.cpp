//type:fp
//options_all:--cppcli
// for each, STL pattern
struct A {
  int *begin();
  int *end();
};
int main() {
  A a;
  for each (auto i in a) {
    int j = i;
  }
}
