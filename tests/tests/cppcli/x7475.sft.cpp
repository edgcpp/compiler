//type:fn
//options_all:--cppcli
// Parameter arrays
template <class T>
void Foo2(...T^ k)
{
}
int main() { 
  Foo2<int>(1);  // Deduction failure
}
