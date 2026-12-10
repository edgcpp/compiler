//type:fp
//options_all:--cppcli
// EDGcpfe/11540
using namespace System;
ref class R {
  int X, Y;
public:
  R(int x, int y) : X(x), Y(y) {}
  R^ operator+(R^ param) {
    return gcnew R(this->X + param->X, this->Y + param->Y);
  }
  virtual String^ ToString() override {
    return String::Format("({0},{1})", X, Y);
  }
};

int main() {
  R^ hr = gcnew R(2, 2);        // handle to raw type R
  R r(10, 10);                          // raw type R
  Console::WriteLine(hr + hr);
  Console::WriteLine(r + hr);
}
