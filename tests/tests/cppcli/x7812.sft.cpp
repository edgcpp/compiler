//type:fn
//options_all:--cppcli
ref class R { };
ref class A {};
generic <class T>
where T : R
void f(A ^a) {
  safe_cast<T>(a); // Error
}
