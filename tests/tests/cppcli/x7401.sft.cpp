//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
int main() {
  int i = 1;
  D ^h = gcnew D(i); // Error
}




