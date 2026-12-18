//type:fp
//options_all:--type_traits_helpers
//options:--c++11 --g++;fn:--c++14:--c++14 --gnu_version 150300:--c++11 --clang:--ms_c++20 --microsoft_version 1952;fn:--c++11
//remark:Default constructors of classes that inherit abstractness

// CWG 1658 excludes virtual bases of abstract classes from the deletion check.
// Microsoft mode and GNU C++11 mode still check them for inherited abstractness.
namespace original {
class ExecutorUnit {
  ExecutorUnit();
  virtual void Process() = 0;
};

// Both derived classes are abstract through the inherited pure virtual
// Process(), so neither constructor initializes ExecutorUnit.
class OutputExecutorUnit : virtual ExecutorUnit {};

class TestOutputExecutorUnit : OutputExecutorUnit {
  TestOutputExecutorUnit() {}
};
}

namespace defaulted {
struct Concrete;
struct VirtualBase {
  virtual void f() = 0;
private:
  VirtualBase();
  friend struct Concrete;
};

// The same rule applies to a default constructor defaulted in the class.
struct Abstract : virtual VirtualBase {
  Abstract() = default;
};

struct Concrete : Abstract {
  void f() override;
};

// The most-derived class initializes VirtualBase using its friend access.
Concrete object;

// Concrete classes without access have deleted default constructors for
// both indirect and direct virtual bases.
struct WithoutAccess : Abstract {
  void f() override;
};

struct DirectWithoutAccess : virtual VirtualBase {
  DirectWithoutAccess() = default;
  void f() override;
};

static_assert(!__is_abstract(WithoutAccess), "f has a concrete override");
static_assert(!__is_constructible(WithoutAccess), "indirect virtual base");
static_assert(!__is_constructible(DirectWithoutAccess), "direct virtual base");
}

namespace implicit_overrides {
struct Concrete;
struct VirtualBase {
  virtual ~VirtualBase() = 0;
  virtual Concrete& operator=(const Concrete&) = 0;
private:
  VirtualBase();
};

// The implicit destructor and copy assignment operator override the pure
// virtual functions, so Concrete must initialize VirtualBase.
struct Concrete : virtual VirtualBase {};

static_assert(!__is_abstract(Concrete), "implicit special member overrides");
static_assert(!__is_constructible(Concrete), "inaccessible virtual base");
}

namespace declared_abstract {
class VirtualBase {
  VirtualBase();
};

// Microsoft mode skips the virtual base when the class declares the pure
// virtual function itself. GNU C++11 mode checks it either way.
struct Implicit : virtual VirtualBase {
  virtual void f() = 0;
};

struct Defaulted : virtual VirtualBase {
  Defaulted() = default;
  virtual void f() = 0;
};

struct FromImplicit : Implicit {
  FromImplicit() {}
};

struct FromDefaulted : Defaulted {
  FromDefaulted() {}
};
}
