//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
ref class A {
public:
 void f(int);
// void f(int, float);
 void f(float);
};
ref class B : A { };
int main() {
 B ^hb = nullptr;
 D ^h = gcnew D(hb, &B::f);      // Error
}
