//type:cn
//options_all:--cppcli
// static operator functions
ref class A {
public:
  static int operator [](A, int) { return 1; };
};
