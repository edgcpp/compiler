//type:fn
//options_all:--cppcli
int main() {
  int i = 1;
  (i ? "ab" : "def") + (i ? "ab" : "def");  // Error
  (i, "gh") + (i, "gh");  // Error
}
