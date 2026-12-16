//type:fp
//options_all:--cppcli --parse
// for each
template <class T> void f(T p) {
  T a[] = { 1, 2, 3 };
  for each (int i in a) {
    int j = i;
  }
}
