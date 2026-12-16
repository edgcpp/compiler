//type:fp
//options_all:--cppcli --parse_templates -tused
// T::typeid
template <class T> void f(T p) {
  T::typeid;
};
int main() {                       
 f(1);
}

