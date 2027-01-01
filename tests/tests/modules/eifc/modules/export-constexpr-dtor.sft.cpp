//type:fn
//options_all:--c++20 --modules --module_interface

export module foo;

/* An object of a class with a non-trivial destructor is dynamically
   initialized (its destruction needs run-time code), so its initializer is
   not written to the module interface file. */
struct Tracked {
  int value;
  constexpr ~Tracked() {}
};

export constexpr Tracked tracked{1};
