//type:fp
//options:--microsoft --ms_c++17:--c++17 --g++ --ms_extensions:--c++17 --clang --ms_extensions
//require:BACK_END_IS_C_GEN_BE 1
//filter:awk '/^struct SelfImported global_self/ { self=($0 ~ /_ZTV|__vtbl__/) ? "static vtable" : "no static vtable" } /^struct First global_first/ { mutual=($0 ~ /_ZTV|__vtbl__/) ? "static vtable" : "no static vtable" } /^struct Derived global_derived/ { bases=($0 ~ /_ZTV|__vtbl__/) ? "static vtable" : "no static vtable" } END { print "self reference: " self; print "mutual references: " mutual; print "later base: " bases }' Test_name.int.c
//remark: imported vtable search through cyclic reference members

// A reference member can lead back to the class currently being checked.
// The search must stop on that path and still examine later fields or bases.

struct __declspec(dllimport) Imported {
  virtual void f();
};

struct SelfPlain {
  const SelfPlain& self = *this;
};

struct SelfImported {
  const SelfImported& self = *this;
  Imported member;
};

SelfPlain global_plain{};
SelfImported global_self{};

struct First;
struct Second;
extern First global_first;
extern Second global_second;

struct First {
  const Second& other = global_second;
  Imported member;
};

struct Second {
  const First& other = global_first;
};

First global_first{};
Second global_second{};

struct Derived;
extern Derived global_derived;

struct CycleBase {
  const Derived& again = global_derived;
};

struct ImportedMemberBase {
  Imported member;
};

struct Derived : CycleBase, ImportedMemberBase {};

Derived global_derived{};
