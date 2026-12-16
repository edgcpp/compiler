//type:fp
//options_all:--cppcli --parse
// EDGcpfe/12519
template <class T> void f(T p) {
  for each (auto& v in p)
    for each (auto& i in v);
}
