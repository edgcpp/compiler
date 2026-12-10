//type:fp
//type:fp
//options_all:--cppcli --parse_templates -tused
// T::typeid
template <class T> auto f(T p) -> decltype(T::typeid);
int main() {                       
  System::Type ^h = f(1);
}
