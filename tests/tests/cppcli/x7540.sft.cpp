//type:fp
//options_all:--cppcli
// ! operator overloading, handle
ref class A {};
generic <class T> void f(T t) {
  if (!t) {}
  A ^h = nullptr;
  if (!h) {}
}
