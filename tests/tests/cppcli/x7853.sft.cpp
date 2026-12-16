//type:fp
//options_all:--cppcli
// EDGcpfe/12576, MS 339328
void f(System::Object^);
int f(int^);
int main() {
  int i = f(123);
}
