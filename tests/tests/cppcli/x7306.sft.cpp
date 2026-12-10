//type:fp
//options_all:--cppcli
// T::typeid
struct A {};
typedef const A T;
int main() {
  T::typeid;
}
