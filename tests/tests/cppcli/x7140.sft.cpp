//type:fp
//options_all:--cppcli
// Boxing
value class A { };
int main() {
  A a;
  A ^h = a;
  h = (A ^)a;
  h = static_cast<A ^>(a);
}
