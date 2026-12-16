//type:fp
//options_all:--cppcli
// EDGcpfe/12229
// Bug in dealing with missing "this" argument in overload resolution.
public ref struct R {
  R^ operator *(R^ rhs);
  R% operator=(R const% rhs) {
    return *this;
  }
};
