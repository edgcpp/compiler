//type:fn
//options_all:--cppcli
// initonly
ref class R {
  R();
  static R();
  initonly static int x;
};

static R::R() { x = 1; }
R::R() { x = 1; }
