//type:fp
//options_all:--cppcli
// EDGcpfe/12228
// Constructor that copies native class using tracking referemnce is not
// considered a copy constructor (proposed by Mark Hall)
struct N {
  N() { }
  N(N &rhs) { }
  N(N %rhs) { }
};
void f() {
  N n, %tn = n;
  throw tn;
}

