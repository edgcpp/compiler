//type:fp
//options_all:--cppcli
// Overloading on handles
extern "C" int printf(const char *, ...);
ref class A {
public:
 A operator !=(A) { printf("1\n"); return A(); }
 A(const A%) {}
 A() {}
};
int main() {
 A ^h = nullptr;
 h != *h;  // Calls operator!=, contrary to what ECMA spec seems to imply
}
