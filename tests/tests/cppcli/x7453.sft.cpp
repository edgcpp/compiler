//type:fp
//options_all:--cppcli
// throw allows handles
ref class A {};
int main() {
  A^h = nullptr;
  throw h;
}
