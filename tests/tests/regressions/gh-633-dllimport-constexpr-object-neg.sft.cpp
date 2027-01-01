//type:fn
//options:--microsoft --ms_c++17:--c++17 --g++ --ms_extensions
//remark: constant imported objects cannot use direct vtable references

// Constructors remain usable during constant evaluation, but constexpr
// variables would store direct imported-vtable references in static data.

struct __declspec(dllimport) Explicit {
  constexpr Explicit() noexcept = default;
  virtual void f();
};

struct __declspec(dllimport) Implicit {
  virtual void f();
};

static_assert((Explicit{}, true), "");
static_assert((Implicit{}, true), "");

constexpr Explicit explicit_object{};
constexpr Implicit implicit_object{};
