//type:cn
//options_all:--cppcli
// explicit conversion functions
ref struct A {
  explicit operator bool();
};
int main() {
  A ^h = nullptr;
  (void)bool(*h);  // Okay
  if (*h) {}  // Error
  bool b = *h;  // Error
}
