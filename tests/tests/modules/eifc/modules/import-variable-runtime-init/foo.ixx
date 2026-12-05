export module foo;

int side_effect() { return 1; }

/* These variables have runtime initializers.  An importing translation unit
   cannot use such an initializer as a constant value, and the variables are
   defined by the module itself. */
export int counter = side_effect();
export const int lazy_value = side_effect();

struct Widget {
  int value;
  Widget(int v);
};
Widget::Widget(int v) : value(v) {}
export Widget widget{1};
