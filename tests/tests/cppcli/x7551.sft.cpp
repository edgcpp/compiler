//type:fn
//options_all:--cppcli
// Unconstrained generic type can't always be used as handle
generic <class T>
void f(T t) {
  t && t;
}
