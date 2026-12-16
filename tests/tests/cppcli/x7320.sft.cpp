//type:fp
//options_all:--cppcli
// safe_cast
ref class A {};
ref class B : A {};
template <class T> auto f(T ^p) -> decltype(safe_cast<A ^>(p));
int main() {
  B ^h = nullptr;
  f(h);
}

