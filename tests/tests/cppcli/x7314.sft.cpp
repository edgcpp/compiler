//type:fp
//options_all:--cppcli
// safe_cast
ref class A {};
ref class B : A {};
int main() {
  B ^h = nullptr;
  safe_cast<A ^>(h); // No runtime check
}                


