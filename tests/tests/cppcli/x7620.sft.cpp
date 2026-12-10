//type:fp
//options_all:--cppcli
// Handle to interface can be converted to System::Object^
interface class I {};
interface class I2 : I {};
value class V : I2 {};
void f(System::Object ^);
void f(I2 ^);
int main() {
  V ^h = gcnew V;
  f(h);
}

