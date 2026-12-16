//type:fn
//options_all:--cppcli
// Delegate gcnew, unbound
ref class A;
delegate void D(A ^, int, float);
ref class A {
public:
 void f(int);
 void f(int, float);
 static void f(A ^, int, float);
};
ref class B : A {};
int main() {
 D ^h = gcnew D(&B::f);  // Ambiguous
}


