//type:fn
//options_all:--cppcli
// EDGcpfe/12489
ref struct A {
public:
  A();
private:
  A(char *);
  A(int);
  A(float *);
};
int main() {
  A ^h = gcnew A(1);
}
