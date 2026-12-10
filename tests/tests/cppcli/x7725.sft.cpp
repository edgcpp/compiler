//type:fp
//options_all:--cppcli
// Delegate creation with non-member function
delegate void D(int);
void f(int);
int main() {
  gcnew D(f);
}
