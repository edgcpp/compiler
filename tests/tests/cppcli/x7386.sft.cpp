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
 B ^hb = nullptr;
 D ^h = gcnew D(hb, B::f);  // Error
}

