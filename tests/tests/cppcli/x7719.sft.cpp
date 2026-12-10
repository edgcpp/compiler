//type:fp
//options_all:--cppcli
// Reduced from safecast_UDC_t13_001.C:
value struct V1 {};
ref struct R {
  operator V1();
};
int main() {
  R^ r = gcnew R();
  V1 v1 = safe_cast<V1>(r);
  (V1)(r);
}
