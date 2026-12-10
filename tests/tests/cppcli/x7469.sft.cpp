//type:fp
//options_all:--cppcli
// Parameter arrays
template <class T>
void Foo3(...array<T>^ k)
{
}
int main() { 
  Foo3(gcnew array<int>(4));
  Foo3(4,5,6);                
}
