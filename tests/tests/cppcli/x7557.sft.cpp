//type:fp
//options_all:--cppcli
// throw of value-constrained generic
generic <class T>
where T : value class
void f(T t) {
 throw t;  // Okay
}
