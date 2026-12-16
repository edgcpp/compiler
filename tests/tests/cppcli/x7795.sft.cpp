//type:fp
//options_all:--cppcli
// gcnew of String with String operand skips the gcnew.
int main() {
  System::String ^s = gcnew System::String("abc" + 1);
}
