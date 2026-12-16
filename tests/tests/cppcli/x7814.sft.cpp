//type:fn
//options_all:--cppcli
ref class R { };
ref class A {};
generic <class T>
where T : R
void f(T t) {
 A ^a = safe_cast<A ^>(t);  // VC10 : error
}
