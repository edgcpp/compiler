//type:fp
//options_all:--cppcli
// Traditional conversion function of class X can be used to convert an X^ to
// another type.  But not for a conversion that cane be done as a standard
// conversion.
extern "C" int printf(const char *, ...);
ref class R {
public:
  operator R^() { printf("1\n"); return nullptr; }
};
int main() {
  R ^rh = gcnew R;
  R ^h2 = (R ^)rh;
}
