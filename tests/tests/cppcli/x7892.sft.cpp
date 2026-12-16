//type:fp
//options_all:--cppcli
// EDGcpfe/12668
void f(int^ i) {}
void f(const int^ i) {}
int main()
{
  f(1);
}
