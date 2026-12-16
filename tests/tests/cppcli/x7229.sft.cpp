//type:cn
//options_all:--cppcli
// Overloading on handles
ref class A {
public:
 A operator ==(A);
 A(const A%);
 A();
};
int main() {
 A ^h = nullptr;
 h == *h;  // Should not use operator==
}
