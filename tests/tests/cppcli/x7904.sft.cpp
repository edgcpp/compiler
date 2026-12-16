//type:fp
//options_all:--cppcli
// EDGcpfe/12489
// Diagnosis of inaccessible functions in overload resolution
ref struct A {
private:
  void f(char *);
public:
  void f(int);
};
int main() {
  A ^h = gcnew A();
  h->f(1);
}
