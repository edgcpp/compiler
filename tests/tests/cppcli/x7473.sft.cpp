//type:fn
//options_all:--cppcli
// Parameter arrays
template <class T>
void Foo2(...array<T>^ k)
{
}
int main() { 
  Foo2(1, 2.0);
}
