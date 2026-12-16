//type:fn
//options_all:--cppcli
// Delegate gcnew
ref class A;
delegate void D(int, float);
ref class B {
public:
// void f(int);
 void f(int, float);
};
int main() {
 B ^hb = nullptr;
 D ^h = gcnew D(*hb, &B::f);  // Error
}


