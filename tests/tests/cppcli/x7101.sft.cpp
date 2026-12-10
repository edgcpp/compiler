//type:cn
//options_all:--cppcli
ref class A {
public:
  int i;
};
void f(int &);
//void f(int);
int main() {
  A ^h = nullptr;
  f(h->i);
}
