//type:fp
//options_all:--cppcli
ref class R { };
generic <class T, class U>
void f(T t, U u) {
  safe_cast<T>(u);
}
