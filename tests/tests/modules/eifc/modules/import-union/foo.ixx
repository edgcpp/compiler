export module foo;

export union U {
  int i;
  float f;
};

export int get(U u) { return u.i; }
