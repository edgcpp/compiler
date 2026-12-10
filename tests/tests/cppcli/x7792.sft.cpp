//type:fp
//options_all:--cppcli
// EDGcpfe/12387
// ? and , over string literals can be treated as System::String.
int main() {
  int i = 1;
  System::String ^ p = i ? "abc" : "def";  // Okay
  p = i ? "ab" : "def";  // Okay
  p = (i, "gh");  // Okay
  (i ? "ab" : "def")->ToString();  // Okay
  (i ? "abc" : "def")->ToString();  // Okay
  (i, "gh")->ToString();  // Okay
}
