//type:fp
//options_all:--cppcli
ref class A {
public:
  static void f(int);
};
int main() {
  &A::f;  // Okay, though VC10 rejects thinking it's a pointer-to-member
}
