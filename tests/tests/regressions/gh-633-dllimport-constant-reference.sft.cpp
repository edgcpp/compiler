//type:fp
//options:--microsoft --ms_c++20:--c++20 --g++ --ms_extensions:--c++20 --clang --ms_extensions
//remark: references to existing imported objects need no vtable initializer

// The address of an existing imported object can initialize a constexpr or
// constinit reference without storing that object's vtable pointer.

struct __declspec(dllimport) Imported {
  virtual void f();
};

extern Imported existing;
constexpr const Imported& constexpr_reference = existing;
constinit const Imported& constinit_reference = existing;

// A wrapper with a reference member also stores only the object's address.
struct Wrapper {
  Imported& ref;
};

constinit Wrapper wrapper{existing};
constexpr Wrapper constant_wrapper{existing};
static_assert(&constant_wrapper.ref == &existing);
