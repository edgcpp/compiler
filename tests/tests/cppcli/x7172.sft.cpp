//type:fp
//options_all:--cppcli
ref class A { };
ref class B : A { };
void f(A ^);
void f(B ^) {}
int main() {
  B ^h = nullptr;
  f(h);
}
