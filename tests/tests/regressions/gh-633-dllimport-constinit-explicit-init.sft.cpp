//type:fn
//options:--microsoft --ms_c++20:--c++20 --g++ --ms_extensions
//remark: explicitly initialized constinit imported class cannot link

// A folded initializer would place a direct imported-vtable reference in
// static storage, which the Microsoft and GNU import libraries cannot link.

struct __declspec(dllimport) Imported {
  constexpr Imported() noexcept = default;
  virtual void f();
};

constinit Imported explicit_constinit{};

// A nontrivial destructor requires a dynamic init entry even when the
// initializer is constant and would store a direct vtable reference.
struct __declspec(dllimport) ImportedWithDestructor {
  constexpr ImportedWithDestructor() noexcept = default;
  ~ImportedWithDestructor();
  virtual void f();
};

constinit ImportedWithDestructor with_destructor{};

// Name the class that owns the imported vtable, even through a member.
struct Wrapper {
  Imported member;
};

constinit Wrapper wrapper{};
