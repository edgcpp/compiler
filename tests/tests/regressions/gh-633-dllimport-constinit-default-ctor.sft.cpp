//type:fn
//options:--microsoft --ms_c++20:--c++20 --g++ --ms_extensions
//remark: default-initialized constinit imported objects cannot link

// Constant initialization of either constructor form would create a direct
// imported-vtable reference that cannot link in Microsoft or GNU mode.

struct __declspec(dllimport) ImportedExplicit {
  constexpr ImportedExplicit() noexcept = default;
  virtual void run();
};

constinit ImportedExplicit explicit_constinit;

struct __declspec(dllimport) ImportedImplicit {
  virtual void run();
};

constinit ImportedImplicit implicit_constinit;
