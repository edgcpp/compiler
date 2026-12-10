//type:fp
//options_all:--cppcli
// EDGcpfe/11365
ref class A {
public:
 static int operator+=(A^, int) { return 0; }
};
int main() {
 A ^h = nullptr;
 int i = (h += 1);  // VC10 accepts
}
