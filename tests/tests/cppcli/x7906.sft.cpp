//type:fn
//options_all:--cppcli
// EDGcpfe/12489
// Diagnosis of inaccessible functions in overload resolution
ref struct A {
private:
  A();
};
int main() {
  A ^h = gcnew A;
}
