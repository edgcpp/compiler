//type:fp
//options_all:--cppcli -tused
// Boxing in rescan
value class A { };
template <class T> auto f(T p) -> decltype((T ^)p) { return nullptr; }
int main() {
  A a;
  A ^h = f(a);
}
