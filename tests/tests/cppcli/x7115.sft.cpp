//type:cn
//options:--microsoft_version=1310:--cppcli;fp
struct A {
  __declspec(property(get=getp1,put=putp1)) int p1[3][2];
  int getp1(int, int);
  int putp1(int, int, int);
};
int main() {
  A *h = 0;
  h->p1[1][2] = 1;
  h->p1[1, 2] = 1;
}
