//type:fp
//options_all:--cppcli
generic <class T>
where T : ref class
void f(T t) {
  double d = 0;
  double ^h = nullptr;
  safe_cast<double ^>(t);  // Okay
  safe_cast<T>(h);  // Okay
  safe_cast<T>(d);  // Okay
}
