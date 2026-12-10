//type:cn
//options_all:--cppcli
// safe_cast
ref class A {};
ref class B : A {};
int main() {
  const B ^h = nullptr;
  static_cast<A ^>(h); // Error, casts away constness
  safe_cast<A ^>(h); // Error, casts away constness
}                


