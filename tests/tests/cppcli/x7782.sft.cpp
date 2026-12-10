//type:fp
//options_all:--cppcli
// Overload resolution comparison of addition of cv-qualifiers under
// handle in the presence of a tracking ref to a handle.
ref class A {
};
struct bad;
bad f(const A ^%);
int f(A ^%);
int main() {
  A ^h = gcnew A;
  int i = f(h);
}
