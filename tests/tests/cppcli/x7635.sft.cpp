//type:fn
//options_all:--cppcli
// EDGcpfe/12045
// Conversions on CLI array subscripting
extern "C" int printf(const char *, ...);
int i;
struct A {
 operator array<int, 2> ^() {
   printf("1\n");
   return gcnew array<int, 2>(2, 2);
 }
 int& operator[](int) { printf("2\n"); return i; }
};
int f() { printf("f\n"); return 1; }
int g() { printf("g\n"); return 2; }
int main() {
 A a;
 a[f(), g()] = 1;   // Okay MSVC, prints f g 2; EDG doesn't accept
 a[1] = 1;  // Okay MSVC, prints 2
}
