//type:fp
//options_all:--cppcli
// Unboxing
value class A {};
template <class T> auto f(T ^h, A ^p) -> decltype((T)(A)p);
int main() {
  A a;
  A ^h = a;
  f(h, a);
}
