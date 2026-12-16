//type:fp
//options_all:--cppcli --parse
// for each
template <class T> void f(T p) {
  T a;
  for each (int i in a) {
    int j = i;
  }
}
