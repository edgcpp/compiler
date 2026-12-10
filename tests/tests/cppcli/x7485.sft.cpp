//type:fp
//options_all:--cppcli
// static conversion functions
// EDGcpfe/11706
ref class A {
public:
 static operator int (A);
 A(const A%);
};
int main() {
 A ^h = nullptr;
 int x[5];
 x[*h] = 1;
 int i = *h;
 i = int(*h);
}
