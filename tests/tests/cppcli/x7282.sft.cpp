//type:fp
//options_all:--cppcli
// Delegates
delegate void MyFunction(int value);
int main() {
  MyFunction^ d = nullptr;
  d(10);
  d = d + d;
  d = d - d;
}
