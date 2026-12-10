//type:fn
//options:--microsoft --ms_c++20:--c++20 --g++ --ms_extensions:--c++20 --clang --ms_extensions
//remark: nonconstant explicit constinit initializer diagnoses constant expression

// This initializer cannot be folded.  The explicit-initializer path must
// reach the constant-expression diagnostic for constinit declarations.

struct __declspec(dllimport) Imported {
  Imported() noexcept;
  virtual void f();
};

constinit Imported explicit_constinit{};
