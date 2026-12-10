//type:fp
//options_all:--cppcli
ref class R { };
ref class A : public R {};
generic <class T>
where T : R
void f(A ^a) {
  safe_cast<T>(a); // Okay
}
