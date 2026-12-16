//type:fp
//options_all:--cppcli
// for each
struct A { A(int); A(const A&); ~A(); };
int main() {
  A a[] = { 1, 2, 3 };
  for each (A i in a) {
    A j = i;
  }
}

