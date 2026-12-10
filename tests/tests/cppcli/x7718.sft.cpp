//type:fp
//type:fp
//options_all:--cppcli
// Overloading on handles
extern "C" int printf(const char *, ...);
struct X {};
ref class A {
public:
 X operator !=(A) { printf("1\n"); return X(); }
 A(const A%) {}
 A() {}
};
int main() {
 A ^h = nullptr;
 X x = h != *h;  // Calls operator!=, contrary to what ECMA spec seems to imply
}
