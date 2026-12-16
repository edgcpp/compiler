//type:fn
//options_all:--cppcli
// Traditional conversion function of class X can be used to convert an X^ to
// another type.  But not a static conversion function.
ref class R {
public:
  static operator int(const R%);
};
int main() {
  R ^rh = gcnew R;
  int i = (int)rh;
}
