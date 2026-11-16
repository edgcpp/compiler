//type:fp
//options:--microsoft --ms_c++17:--c++17 --g++ --ms_extensions:--c++17 --clang --ms_extensions
//require:BACK_END_IS_C_GEN_BE 1
//filter:awk -v RS=';' '{ if ($0 ~ /struct Wrapper global_wrapper =/) { found=1; if ($0 ~ /_ZTV|__vtbl__/) static_vtable=1 } if ($0 ~ /struct Wrapper constant_wrapper =/) { constant_found=1; if ($0 ~ /_ZTV|__vtbl__/) constant_vtable=1 } if ($0 ~ /static (const )?struct Imported[[:space:]]+__T[0-9]+[[:space:]]+=/ && $0 ~ /_ZTV|__vtbl__/) static_temp=1; if ($0 ~ /global_wrapper[.]member/ && $0 ~ /__vptr|__ct__8ImportedFv/) dynamic_member=1 } END { print "global wrapper: " (found ? (static_vtable ? "static vtable" : "no static vtable") : "missing"); print "static imported temporary: " (static_temp ? "yes" : "no"); print "dynamic member initialization: " (dynamic_member ? "yes" : "no"); print "constexpr wrapper: " (constant_found ? (constant_vtable ? "static vtable" : "no static vtable") : "missing") }' Test_name.int.c
//remark: default member initializer of an imported polymorphic class

// An ordinary namespace-scope aggregate must initialize the imported member
// dynamically in Microsoft and GNU modes.  The default member initializer
// must not fold first and leave the aggregate or an intermediate temporary
// with a static vtable reference.  Construction remains usable in a constant
// expression, and Clang mode can store a constexpr object statically.

struct __declspec(dllimport) Imported {
  virtual void f();
};

struct Wrapper {
  Imported member{};
};

Wrapper global_wrapper{};
static_assert((Wrapper{}, true), "");
#if defined(__clang__)
constexpr Wrapper constant_wrapper{};
const Wrapper *constant_wrapper_ptr = &constant_wrapper;
#endif
