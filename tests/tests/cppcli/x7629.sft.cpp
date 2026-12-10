//type:fp
//options_all:--cppcli
// Interface type considered polymorphic in dynamic_cast
value class V {};
int main() {
  System::Object ^h = gcnew V;
  dynamic_cast<V ^>(h);
}
