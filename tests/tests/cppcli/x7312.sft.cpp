//type:cn
//options_all:--cppcli
// safe_cast
ref class B {};
int main() {
  const B ^h = nullptr;
  static_cast<B ^>(h); // Error, casts away constness
  safe_cast<B ^>(h); // Error, casts away constness
}                


