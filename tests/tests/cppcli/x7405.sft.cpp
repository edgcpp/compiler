//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
class B {
public:
 void f(int);
 void f(int, float);
};
int main() {
 D ^h = gcnew D(&B::f);      // Error
}
