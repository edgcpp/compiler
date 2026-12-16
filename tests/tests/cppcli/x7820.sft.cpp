//type:fp
//options_all:--cppcli
generic <class T, class U>
where T : ref class
where U : value class
void f(T t, U u) {
  safe_cast<T>(u);  // Okay
}
