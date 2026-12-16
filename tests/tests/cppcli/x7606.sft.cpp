//type:fp
//options_all:--cppcli
// System type as return type gets changed to fundamental type.
System::Int32 f();
int main() {
  f() + 1;
}
