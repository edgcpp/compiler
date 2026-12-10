//type:fp
//options_all:--cppcli
// generic gcnew
generic <class T>
where T : gcnew()
void f(T t) {
  gcnew T;
}
