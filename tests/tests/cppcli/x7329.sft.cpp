//type:cn
//options_all:--cppcli
value class A {};
int main() {
  interior_ptr<A> p = nullptr;
  A * q = dynamic_cast<A *>(p);
}
