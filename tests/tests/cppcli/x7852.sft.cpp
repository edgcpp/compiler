//type:fp
//options_all:--cppcli
ref class B { };
ref class D : B { };
void f(System::Object ^);
int f(B ^);
int main() {
  D ^h = nullptr;
  int i = f(h);
}
