//type:fp
//options_all:--cppcli
// Unboxing
value class A { };
int main() {
  System::Object ^h = nullptr;
  (A)h;
  System::ValueType ^h2 = nullptr;
  (A)h2;
}
