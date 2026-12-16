//type:fn
//options_all:--cppcli
// EDGcpfe/12489
ref struct A {
public:
  A();
private:
  int operator+(int);
};
int main() {
  A ^h = gcnew A();
  h + 1;
}
