//type:fp
//options_all:--cppcli
// T::typeid
ref class A {};
typedef A %T;
int main() {                       
  T::typeid;
}           
