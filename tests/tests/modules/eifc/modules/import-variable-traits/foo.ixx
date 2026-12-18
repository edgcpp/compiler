export module foo;

export thread_local int counter = 3;

export struct S {
  int value;
};

export int S::*member_ptr = &S::value;

/* Non-exported variables whose initializers cannot be represented in the
   module interface file are fine:  they have internal linkage, so importing
   translation units never need their values. */
constexpr double impl_ratio = 1.5;
const int impl_length = sizeof("abc");

/* An exported const variable with a runtime initializer cannot be used in a
   constant expression, so its initializer is not needed by importers
   either. */
export int load(const char *s);
export const int runtime_value = load("abc");

export double scaled() { return impl_ratio * impl_length; }
