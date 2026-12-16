//type:fp
//options_all:--cppcli
// safe_cast
ref class A {};
ref class B : A {};
int main() {
  A ^h = nullptr;
  safe_cast<const B ^>(h); // Requires runtime check
}                


