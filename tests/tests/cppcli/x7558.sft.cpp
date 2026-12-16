//type:fn
//options_all:--cppcli
// Conversion of nullptr to generic type
generic <class T>
void f(T t) {
  (T)nullptr;  // Error, could be value type
}
