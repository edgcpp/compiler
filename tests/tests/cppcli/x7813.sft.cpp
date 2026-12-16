//type:fp
//options_all:--cppcli
ref class R { };
ref class A : public R {};
generic <class T>
where T : R
void f(T t) {
 A ^a = safe_cast<A ^>(t);  // VC10 : okay
}
