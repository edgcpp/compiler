//type:fp
//options_all:--cppcli
// ECMA 34.5.1
value struct V {
  virtual int GetHashCode() override { return 0; }
};
int main() {
  V v;
  //v.GetHashCode(); // calls V::GetHashCode
  v.ToString();	// calls ValueType::ToString
}
