//type:fp
//options:--c++20 --clang --ms_extensions
//remark: Clang mode allows constant-initialized imported objects

// Clang mode can emit a local vtable copy for these constant-initialized
// objects, including the default-initialized ones.

struct __declspec(dllimport) Explicit {
  constexpr Explicit() noexcept = default;
  virtual void f();
};

struct __declspec(dllimport) Implicit {
  virtual void f();
};

constinit Explicit explicit_braced{};
constinit Explicit explicit_default;
constinit Implicit implicit_braced{};
constinit Implicit implicit_default;
