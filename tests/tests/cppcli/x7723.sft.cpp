//type:fp
//options_all:--cppcli
// Reduced from Microsoft cstylecast_UDC_t13_001.C:
value struct V1 {};
ref struct RBase {
  operator V1();
};
void f(RBase ^r) {
  V1 v1 = (V1)r;
}

