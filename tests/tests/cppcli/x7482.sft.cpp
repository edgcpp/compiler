//type:fn
//options_all:--cppcli
// initonly field references
ref class B {
public:
  initonly int i;
  B() {
    i = 1;
    int j = 1;
    (*this).i = 1;
    &i;  // VC10 doesn't give an error
  }
};
void f(int %);
int main() {
  B ^h = gcnew B();
  h->i = 1;  // Error
  int i = h->i;  // Okay
  &h->i;  // Error
  int %r = h->i;  // Error
  f(h->i);  // Error
} 
