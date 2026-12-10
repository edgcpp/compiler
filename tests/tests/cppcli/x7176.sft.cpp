//type:fp
//options_all:--cppcli
// Boxing and handle conversions in overload resolution
value class A {};
void f(A ^);
void F(System::Object^ o) {}
int main() {
  A a;
  f(a); // Calls f(A ^)
}
