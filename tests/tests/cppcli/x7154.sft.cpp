//type:fp
//options_all:--cppcli -tused
// Boxing
value class A { };
template <class T> auto f(T p, A a) -> decltype((T ^)(A ^)a) { return nullptr; }
int main() {
  A a;
  A ^h = f(a, a);
}
