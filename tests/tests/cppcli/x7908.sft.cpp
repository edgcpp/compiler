//type:fn
//options_all:--cppcli
// EDGcpfe/12489
// Diagnosis of inaccessible functions in overload resolution
ref struct A {
public:
  A();
private:
  A% operator=(int);
};
int main() {
  A ^h = gcnew A();
  *h = 1;
}
