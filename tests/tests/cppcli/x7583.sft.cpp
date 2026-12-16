//type:fp
//options_all:--cppcli
ref class A {
public:
 A(int);
};
ref class B {
public:
 static operator B(int);
 B(const B%);
};
int main() {
 gcnew A(1);  // VC10: okay
 gcnew B(1);  // VC10: okay
}
