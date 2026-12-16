//type:fn
//options_all:--cppcli
// Inaccessible conversion functions should be ignored
// Inaccessible conv functions still hide base class conv funcs
extern "C" int printf(const char *, ...);
ref class A {
public:
 operator int() { printf("1\n"); return 0; }
};
ref class B : A {
private:
 operator int() { printf("2\n"); return 0; }
};
int main() {
 B ^h = gcnew B;
 int i = *h;  // Error, no conversion applies
}
