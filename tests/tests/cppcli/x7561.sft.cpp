//type:fn
//options_all:--cppcli
// Conversion of nullptr to generic type
generic <class T> void f(T t) {
  if (nullptr == t) {}  // Okay
  t = nullptr; // Error
}
