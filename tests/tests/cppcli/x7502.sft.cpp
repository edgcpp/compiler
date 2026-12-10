//type:fp
//options_all:--cppcli
// Static conversion functions
ref class A {
public:
 static operator int(A ^);
 A(const A%);
 A();
};
int main() {
 A ^h = gcnew A();
 1 ? 1 : h;
}
