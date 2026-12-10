//type:fn
//options_all:--cppcli
// for each, STL pattern
struct X {
  bool operator!=(const X &);
  int operator*();
//  X operator++();
};
struct A {
  X begin();
  X end();
};
int main() {
  A a;
  for each (int i in a) {
    int j = i;
  }
}
