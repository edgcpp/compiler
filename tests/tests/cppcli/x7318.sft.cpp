//type:fn
//options_all:--cppcli
// safe_cast
ref class A {};
ref class B {};
int main() {
  A ^h = nullptr;
  safe_cast<B ^>(h); // Error
}

