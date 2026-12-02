export module foo;

export thread_local int counter = 3;

export struct S {
  int value;
};

export int S::*member_ptr = &S::value;
