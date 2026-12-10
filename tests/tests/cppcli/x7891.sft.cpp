//type:fp
//options_all:--cppcli
// EDGcpfe/12575
value class V {};
int main() {
  V ^h = V();
  *h;  // Okay
}
