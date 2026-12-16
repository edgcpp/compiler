//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
int main() {
  D ^h = gcnew D(x,);  // Error
}


