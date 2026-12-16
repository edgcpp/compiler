//type:fn
//options_all:--cppcli
// EDGcpfe/12489
ref struct A {
public:
  A(int);
private:
  A();
};
int main() {
  A ^h = gcnew A();
}
