//type:fn
//options_all:--cppcli
// generic gcnew
generic <class T>
void f(T t) {
  gcnew T;
}
