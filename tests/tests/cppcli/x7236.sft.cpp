//type:cn
//options_all:--cppcli
// Overloading on handles
ref class A {
public:
// int operator()(int) { return 0; }
};
int main() {
 A ^h = nullptr;
 int i = h(1);  // VC10 accepts
}

