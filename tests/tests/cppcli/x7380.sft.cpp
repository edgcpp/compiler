//type:fp
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
ref class A {
public:
// void f(int);
 void f(int, float);
};
ref class B : A { };
int main() {
 A ^ha = nullptr;
 D ^h = gcnew D(ha, &B::f); // Okay
}
