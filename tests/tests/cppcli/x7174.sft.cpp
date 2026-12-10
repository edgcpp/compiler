//type:fp
//options_all:--cppcli
// From ECMA standard 14.2.6
//void F(float f) {}
void F(System::Object^ o) {}
int main() {
  F(3.14);  // Calls F(Object ^)
}
