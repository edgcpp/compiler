//type:fp
//options_all:--cppcli
ref class R { };
ref class A { };
generic <class T, class U>
where T : R
where U : A
void f(T t, U u) {
  safe_cast<T>(u);
}
