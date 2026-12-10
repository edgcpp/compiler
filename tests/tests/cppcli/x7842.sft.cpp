//type:fn
//options_all:--cppcli
// EDGcpfe/12519
void f() {
  V<int> vv;
  for each (auto& v in vv)
    for each (auto& i in v);
}
