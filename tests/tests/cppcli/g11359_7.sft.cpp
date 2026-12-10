//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

extern "C" int printf(char const*, ...);

ref struct B {
  virtual property int p {
    int get() { return 1; }
  }
};
ref struct D: B {
  virtual property int p {
    int get() override { return 2; }
  }
};

void f(B ^h) {
  printf("h->p::get() = %d, h->B::p::get() = %d, h->p = %d, h->B::p = %d",
         h->p::get(), h->B::p::get(), h->p, h->B::p);
}
#if 0
int main() {
   f(gcnew D);
}
#endif

