//type:fp
//options_all:--cppcli
// EDGcpfe/11760
// From ECMA-372 34.5.1
value struct V {
virtual int GetHashCode() override {  return 0; }
};

int main() {
  V v;
  v.GetHashCode();
  v.ToString();
}
