//type:fp
//options_all:--cppcli
// Static conversion functions
ref class A {
public:
 static operator int(A ^);
};
int main() {
 A ^h = nullptr;
 (void)int(h);  // Okay
}
