//type:fp
//options_all:--cppcli
// dynamic_cast to generic type constrained by interface is allowed
// (VC10 gives error)
interface class I {};
generic <class T>
where T : I
void f(T t) {
  dynamic_cast<T>(t);
}
