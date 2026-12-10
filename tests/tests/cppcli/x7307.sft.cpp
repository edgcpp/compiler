//type:fp
//options_all:--cppcli
// T::typeid
struct A {};
typedef A *const T;
int main() {
  T::typeid;
}
