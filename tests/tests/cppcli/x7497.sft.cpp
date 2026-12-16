//type:fp
//options_all:--cppcli
// Static conversion functions
ref class B { };
ref class A {
public:
 static operator A%(B ^);
 A(const A%);
 A();
};
int main() {
  B ^h = gcnew B();
  (void)(A %)h;
}
