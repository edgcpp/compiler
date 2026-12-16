//type:cn
//options_all:--cppcli
// initonly field references -- really lvalues
ref class B {
public:
  initonly int i;
  B() {
    i = 1;
  }
};
extern "C" int printf(const char *, ...);
void f(int) { printf("1\n"); }
void f(int %) { printf("2\n"); }
int main() {
  B ^h = gcnew B();
  f(h->i);  // Error, ambiguous
} 
