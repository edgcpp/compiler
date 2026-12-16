//type:fp
//options_all:--cppcli
// for each
int main() {
  array<int> ^h = {1, 2, 3};
  for each (int i in h) {
    int j = i;
  }
}

