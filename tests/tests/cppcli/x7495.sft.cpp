//type:fp
//options_all:--cppcli
// Static conversion functions
ref class A {
public:
 static operator int%(A ^);
 A(const A%);
 A();
};
int main() {
 int %r = gcnew A();
}
