//type:fp
//options_all:--cppcli
// Unboxing
value class A {};
int main() {
  A ^h = nullptr;
  static_cast<A %>(h);
}
