//type:fp
//options_all:--cppcli
// Delegates
delegate void D(int);
int main() {
  D ^h = nullptr;
  h(1);
}

