//type:fp
//options_all:--cppcli
// Unboxing, forced copy
value class A {};
void f(A ^h) {
  A %r = static_cast<A>(h);
}
