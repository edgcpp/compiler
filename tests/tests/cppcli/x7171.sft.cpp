//type:fp
//options_all:--cppcli
// ECMA 34.5.1
value struct V {};
int main() {
  V v;
  interior_ptr<V> p = &v;
  p->ToString();	// calls ValueType::ToString after boxing
}
