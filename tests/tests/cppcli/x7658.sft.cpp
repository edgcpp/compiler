//type:fp
//options_all:--cppcli
// Increment/decrement on C++/CLI properties
ref struct A {
  property int i;
};
extern "C" int printf(const char *, ...);
int main() {
  A ^h = gcnew A;
  int ii = ++h->i + 5;
  printf("ii = %d, h->i = %d\n", ii, h->i);
  return !(ii == 6 && h->i == 1);
}


