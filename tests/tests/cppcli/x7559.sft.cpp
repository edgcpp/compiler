//type:fn
//options_all:--cppcli
// Conversion of nullptr to generic type
generic <class T>
where T : value class
void f(T t) {
  (T)nullptr;  // Error, value type
}
