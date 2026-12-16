//type:fp
//options_all:--cppcli
// EDGcpfe/11365
ref class A {
public:
 static int operator *(A ^) { return 1; };
};
int main() {
 A ^h = nullptr;
 int i = *h;  // VC10 accepts
}
