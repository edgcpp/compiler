//type:cn
//options_all:--cppcli
value class A {};
int main() {
  interior_ptr<A> p = nullptr;
  A * q = static_cast<A *>(p);
}
