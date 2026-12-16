//type:fp
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
ref class B {
public:
//  static void f(int);
  static void f(int, float);
};
int main() {
  D ^h = gcnew D(&B::f);  // Okay
}


