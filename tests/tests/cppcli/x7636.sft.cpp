//type:fn
//options_all:--cppcli
// EDGcpfe/12045
// Conversions on CLI array subscripting
extern "C" int printf(const char *, ...);
int i;
struct A {
 operator array<int> ^() {
   printf("1\n");
   return gcnew array<int>(2);
 }
};
int main() {
 A a;
 1[a] = 1;  // MSVC okay, prints 1; EDG doesn't accept
}
