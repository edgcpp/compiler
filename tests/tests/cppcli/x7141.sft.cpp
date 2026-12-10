//type:fp
//options_all:--cppcli
// Boxing
int main() {
  int a = 1;
  int ^h = a;
  h = 1;
  h = (int ^)a;
  h = static_cast<int ^>(a);
}
