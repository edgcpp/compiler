//type:fp
//options_all:--cppcli
// EDGcpfe/12489
// Diagnosis of inaccessible functions in overload resolution
ref struct A {
public:
  int f(float);
private:
  void f(int);
};
int main() {
  A ^h = gcnew A();
  int i = h->f(1);
}
