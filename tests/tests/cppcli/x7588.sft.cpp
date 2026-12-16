//type:fp
//options_all:--cppcli
// EDGcpfe/11908
ref class X {
public:
 X(const X%);
};
ref class B {
public:
B();
B(const B%);
operator int();
operator X();
};
void f(int);
void g(X);
int main() {
B ^h = gcnew B();
f(*h);  // VC10: okay
g(*h);  // VC10: okay
}
