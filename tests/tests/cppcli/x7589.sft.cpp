//type:fn
//options_all:--cppcli
// EDGcpfe/11908
ref class A {
public:
A(int);
};
ref class B {
public:
static operator B(int);
B(const B%);
};
ref class X {
public:
 X(const X%);
};
ref class C {
public:
 C();
 operator X();
};
void f(A);
void g(B);
void h(X);
int main() {
f(1);  // VC10: error
g(1);  // VC10: okay
C ^c = gcnew C();
h(*c);  // VC10: okay
X x = *c;  // VC10: okay
}
