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
int main() {
(A)(1);  // VC10: error
(B)(1);  // VC10: okay
C ^h = gcnew C();
(X)(*h);  // VC10: okay
}
