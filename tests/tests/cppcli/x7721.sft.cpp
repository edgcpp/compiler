//type:fp
//options_all:--cppcli
extern "C" int printf(const char *, ...);
int main() {
  array<int, 2> ^a = gcnew array<int, 2>(2, 5) { { 1, 2, 3, 4, 5 },
                                                 {6, 7, 8, 9, 10 } };
  for each (int i in *a) {
    printf("%d\n", i);
  }
}
