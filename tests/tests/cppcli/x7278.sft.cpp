//type:fp
//options_all:--cppcli --dep_name -tused
// EDGcpfe/11365
ref class A {
public:
 static int operator+=(A^, int) { return 0; }
};
template <class T> void f(T p) {
  A ^h = nullptr;
  int i = (h += 1);  // VC10 accepts
}
int main() {
  f(1);
}
