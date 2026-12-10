//type:cn
//options_all:--cppcli
// dynamic_cast
struct A {};
int main() {
  interior_ptr<A> p = nullptr;
  A *q = 0;
  dynamic_cast<A *>(p);
  dynamic_cast<interior_ptr<A>>(q);
}                


