//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
ref class A { };
ref class B : A {
public:
// void f(int);
 void f(int, float);
};
int main() {
 A ^ha = nullptr;
 D ^h = gcnew D(ha, &B::f);  // Error
}
