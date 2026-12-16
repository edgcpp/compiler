//type:fp
//options_all:--cppcli
// Static conversion functions
ref class B {
public:
 B();
};
ref class A {
public:
 static operator B ^(A ^);
 A(const A%);
 A();
};
int main() {
 A ^h = gcnew A();
 1 ? gcnew B() : h;
}
