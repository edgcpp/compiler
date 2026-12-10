//type:fp
//options_all:--cppcli
// gcnew of String with String operand skips the gcnew.
int main() {
  int i = 1;
  System::String ^s = gcnew System::String(i ? "one" : "two");
  s = gcnew System::String((i, "two"));
}
