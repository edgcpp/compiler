//type:fp
//options_all:--cppcli
// Traditional conversion function of class X can be used to convert an X^ to
// another type.
ref class R {
public:
  operator int();
};
int main() {
  R ^rh = gcnew R;
  int i = (int)rh;
}
