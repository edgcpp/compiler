//type:fp
//options_all:--cppcli
// for each, STL pattern
struct A {
  int *begin();
  int *end();
};
int main() {
  A a;
  for each (int i in a) {
    int j = i;
  }
}

