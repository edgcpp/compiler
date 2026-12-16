//type:fp
//options_all:--cppcli
// Delegate gcnew, unbound
interface class A;
delegate void D(A ^, int, float);
interface class A {
public:
 void f(int);
 void f(int, float);
};
int main() {
 D ^h = gcnew D(&A::f);  // Okay
}
