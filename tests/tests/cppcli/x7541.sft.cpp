//type:fp
//options_all:--cppcli
ref class A {};
generic <class T>
where T : A
void f(T t) {
  bool b = false;
  if (t && b) {}
}
