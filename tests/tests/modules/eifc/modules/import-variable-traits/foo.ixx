export module foo;

export thread_local int counter = 3;

export constexpr double ratio = 1.5;

export struct S {
  static constexpr int member = 42;
};
