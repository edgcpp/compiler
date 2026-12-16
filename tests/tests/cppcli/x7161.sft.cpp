//type:fp
//options_all:--cppcli
// Unboxing
value class A {};
int main() {
  A ^h = nullptr;
  A %tr = static_cast<A %>(h);
}
