//type:fp
//options:--microsoft --ms_c++17:--c++17 --g++ --ms_extensions:--c++17 --clang --ms_extensions
//require:BACK_END_IS_C_GEN_BE 1
//filter:awk '/^struct (ImportedImplicit|ImportedExplicit|ImportedDynamic|Wrapper) global_/ || /^static struct (ImportedImplicit|ImportedExplicit|ImportedDynamic|Wrapper) (_ZZ|object__L[0-9]+__local_)/ { if (match($0, /(global|local)_(implicit|explicit|member|dynamic)(_braced)?/)) { k=substr($0,RSTART,RLENGTH); split($0,field,";"); seen[k]=1; if (field[1] ~ /_ZTV|__vtbl__/) v[k]=1 } } END { for (k in seen) print k ": " (v[k] ? "static vtable" : "no static vtable") }' Test_name.int.c | sort; sed '/^# [0-9]/d' Test_name.int.c | awk -v RS=';' '/static (const )?struct Imported(Implicit|Explicit)[[:space:]]+__T[0-9]+[[:space:]]+=/ && /_ZTV|__vtbl__/ { if ($0 ~ /ImportedImplicit/) implicit++; else explicit++ } END { print "lifetime temporary implicit static vtables: " implicit+0; print "lifetime temporary explicit static vtables: " explicit+0 }'
//remark: ordinary initialization of imported vtable subobjects

// Namespace-scope and local static objects containing an imported vtable
// require dynamic initialization in Microsoft and GNU modes, even when the
// constructor is constexpr.  This includes default and brace initialization
// and imported class members.  A temporary bound to a static-lifetime
// reference needs the same treatment.  Clang mode may initialize these
// objects statically.  The filtered C output checks named objects and counts
// unnamed temporaries with direct vtable references; the non-constexpr class
// is a dynamic initialization control.

struct __declspec(dllimport) ImportedImplicit {
  virtual void f();
};

struct __declspec(dllimport) ImportedExplicit {
  constexpr ImportedExplicit() noexcept = default;
  virtual void f();
};

// A user-declared constructor provides a dynamic-initialization control.
struct __declspec(dllimport) ImportedDynamic {
  ImportedDynamic() noexcept;
  virtual void f();
};

struct Wrapper {
  ImportedImplicit member;
};

ImportedImplicit global_implicit;
ImportedImplicit global_implicit_braced{};
ImportedExplicit global_explicit;
ImportedExplicit global_explicit_braced{};
Wrapper global_member;
Wrapper global_member_braced{};
ImportedDynamic global_dynamic;

// Lifetime extension gives each temporary static storage duration too.
const ImportedImplicit& global_ref_implicit = ImportedImplicit{};
const ImportedExplicit& global_ref_explicit = ImportedExplicit{};

ImportedImplicit& local_implicit() {
  static ImportedImplicit object;
  return object;
}

ImportedImplicit& local_implicit_braced() {
  static ImportedImplicit object{};
  return object;
}

ImportedExplicit& local_explicit() {
  static ImportedExplicit object;
  return object;
}

ImportedExplicit& local_explicit_braced() {
  static ImportedExplicit object{};
  return object;
}

Wrapper& local_member() {
  static Wrapper object;
  return object;
}

Wrapper& local_member_braced() {
  static Wrapper object{};
  return object;
}

ImportedDynamic& local_dynamic() {
  static ImportedDynamic object;
  return object;
}

const ImportedImplicit& local_ref_implicit() {
  static const ImportedImplicit& ref = ImportedImplicit{};
  return ref;
}

const ImportedExplicit& local_ref_explicit() {
  static const ImportedExplicit& ref = ImportedExplicit{};
  return ref;
}
