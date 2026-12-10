//remark:C++/CLI virtual events
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be


extern "C" int printf(char const*, ...);

delegate int D();

ref struct B {
  virtual event D^ e {
    void add(D^) { printf("add #1\n"); }
    void remove(D^) { printf("remove #1\n"); }
  }
};
ref struct X: B {
  virtual event D^ e {
    void add(D^) override { printf("add #2\n"); }
    void remove(D^) override { printf("remove #2\n"); }
  }
};
void f(B ^h) {
  h->e += nullptr;
  h->B::e += nullptr;
}
#if 0
int main() {
  f(gcnew X);
}
#endif
