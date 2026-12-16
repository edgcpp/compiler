//type:fp
//options_all:--cppcli
// CLI arrays allow pointer as element type
int main() {
  typedef int *PI;
  array<PI> ^a = nullptr;
}
