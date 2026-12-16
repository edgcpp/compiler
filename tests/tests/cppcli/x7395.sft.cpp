//type:fp
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
//void f(int);
void f(int, float);
int main() {
  D ^h = gcnew D(&f);  // Okay
}


