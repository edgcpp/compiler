//type:fp
//options_all:--cppcli
ref struct N {
  operator int &();
};
ref class A {
public:
  N n;
};
void f(int %);
//void f(int);
int main() {
  A ^h = nullptr;
  f(h->n);
}
