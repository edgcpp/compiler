//type:fp
//options_all:--cppcli
// Handle conversions in overload resolution
ref class A {};
ref class B : A {};
void f(A ^);
void F(System::Object^ o) {}
int main() {
  B ^h = nullptr;
  f(h); // Calls f(A ^)
}
