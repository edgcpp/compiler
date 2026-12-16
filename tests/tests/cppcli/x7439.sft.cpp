//type:fn
//options_all:--cppcli
// finally
ref class A {};
int main() {
  try {
  } finally {
L: int i = 1;
  }
  goto L;
}
