//type:fn
//options_all:--cppcli
// EDGcpfe/12489
// Diagnosis of inaccessible functions in overload resolution
ref struct A {
public:
  A();
private:
  A(const A%);
};
void f(A);
int main() {
  A ^h = gcnew A;
  f(*h);
}
