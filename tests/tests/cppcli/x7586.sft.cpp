//type:fp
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
int main() {
(void)A(1);  // VC10: okay
(void)B(1);  // VC10: okay
C ^h = gcnew C();
(void)X(*h);  // VC10: okay
}
