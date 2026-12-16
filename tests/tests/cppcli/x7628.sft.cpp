//type:fp
//options_all:--cppcli
// Interface type considered polymorphic in dynamic_cast
interface class B {};
ref class D : B {};
int main() {
  B ^h = gcnew D;
  dynamic_cast<D ^>(h);
}
