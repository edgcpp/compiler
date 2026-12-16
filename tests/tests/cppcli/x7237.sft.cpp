//type:cn
//options_all:--cppcli
// Overloading on handles
// Overloaded operator->
ref class A {
public:
 A ^operator->();
 A(const A%);
 A();
  int ii;
};
int main() {
 A ^h = nullptr;
 h->ii = 1;
}
