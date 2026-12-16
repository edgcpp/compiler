//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
void f(int);
void f(int, float);
int main() {
  char *p = 0;
  D ^h = gcnew D(p, &f);      // Error
}
