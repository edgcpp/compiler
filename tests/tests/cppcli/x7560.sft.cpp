//type:fn
//options_all:--cppcli
// Boxing of value-constrained generic
value class A {};
generic <class T> void f(T t) {
  A ^h = gcnew A;
  if (h == t) {}  // Error
}
