//type:fp
//options_all:--cppcli
// Static operator functions
ref class A {
public:
  static int operator+=(A^, int) { return 0; }
};
