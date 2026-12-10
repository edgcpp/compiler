//type:fn
//options_all:--cppcli
// hide-by-sig lookup
ref class A {
public:
  void f();
};
ref class B : public A {
public:
  int f;
};
int main() {
  B ^h = nullptr;
  h->f();
}
