//type:fp
//options_all:--cppcli
// safe_cast
template <class T> auto f(T ^p) -> decltype(safe_cast<T>(p));
value class A { };
int main() {                       
  A ^h = nullptr;
  safe_cast<A>(h);  // Unboxing
  f(h);  // Unboxing in rescan
}           
