//type:rp
//options:--c++14 --g++ --gnu_version=150000:--c++14 --clang --clang_version=190100:--c++17 --g++ --gnu_version=150000
//remark:GNU cleanup attribute on objects of an empty class
// A local object of an empty class has char storage in the generated C (to
// give it the C++ size of the class), so its cleanup routine, which takes a
// pointer to the class, is called by way of an adapter routine.  Previously
// the generated C named the cleanup routine itself, which Clang and recent
// GCC versions reject because its parameter type does not match a pointer
// to the storage.
// The cases below check that each cleanup routine is called once with the
// address of its object, and that distinct objects still have distinct
// addresses.  The C++17 compilation also checks that an object in a discarded
// "if constexpr" branch adds no reference to its cleanup routine.  (In Clang
// mode, lambdas are implicitly constexpr in C++17, and the front end rejects a
// cleanup attribute in a constexpr function, so that mode uses C++14.)
// Where an empty class is generated as a struct with one byte of padding
// (e.g., for 32-bit GCC targets), there is no adapter, and the generated C
// names each cleanup routine itself, including those with C linkage, whose
// names are not mangled.

int errors;

#define CHECK(cond) do { if (!(cond)) ++errors; } while (0)

struct Z {};
struct E { int f() { return 1; } };

int num_cleaned;
const void *last_cleaned;

void clean(Z *p) { ++num_cleaned; last_cleaned = p; }
int clean_const(const E *p) { ++num_cleaned; last_cleaned = p; return 0; }
extern "C" void clean_c(Z *p) { ++num_cleaned; last_cleaned = p; }
void clean_array(Z (*p)[3]) { ++num_cleaned; last_cleaned = p; }
extern "C" void clean_int_c(int *p) { ++num_cleaned; last_cleaned = p; }
extern "C" void fortran(int *p) { ++num_cleaned; last_cleaned = p; }

/* Two objects with the same cleanup routine, in nested blocks. */
void two_objects() {
  const void *addr1, *addr2;
  {
    Z z1 __attribute__((cleanup(clean)));
    addr1 = &z1;
    {
      Z z2 __attribute__((cleanup(clean)));
      addr2 = &z2;
      CHECK(addr1 != addr2);
    }
    CHECK(num_cleaned == 1 && last_cleaned == addr2);
  }
  CHECK(num_cleaned == 2 && last_cleaned == addr1);
}

/* Different cleanup routines, including one with a pointer to const
   parameter and a return value, one with C linkage, and one for an array. */
void different_routines() {
  const void *addr_e, *addr_c, *addr_a;
  {
    E e __attribute__((cleanup(clean_const)));
    Z c __attribute__((cleanup(clean_c)));
    Z a[3] __attribute__((cleanup(clean_array)));
    addr_e = &e;
    addr_c = &c;
    addr_a = &a;
    CHECK(e.f() == 1);
    CHECK(addr_e != addr_c && addr_c != addr_a && addr_e != addr_a);
  }
  CHECK(num_cleaned == 3 && last_cleaned == addr_e);
}

/* For comparison, cleanup routines with C linkage for objects of a nonempty
   type, which never need an adapter, including one whose name is a C
   reserved word (which the generated C changes). */
void c_linkage_nonempty() {
  const void *addr_i, *addr_r;
  {
    int i __attribute__((cleanup(clean_int_c))) = 0;
    int r __attribute__((cleanup(fortran))) = 0;
    addr_i = &i;
    addr_r = &r;
  }
  CHECK(num_cleaned == 2 && last_cleaned == addr_i && addr_i != addr_r);
}

/* In an instance of a template. */
template<class T> void in_template() {
  const void *addr;
  {
    T t __attribute__((cleanup(clean)));
    addr = &t;
  }
  CHECK(num_cleaned == 1 && last_cleaned == addr);
}

#if __cplusplus >= 201703L
/* In a discarded "if constexpr" branch, with cleanup routines that are never
   defined, one of which returns an object of a class with a nontrivial
   destructor (which the generated C does not define, or returns through an
   added parameter). */
struct D { ~D() {} };
void never_defined(Z *p);
D never_defined_d(Z *p);
void discarded_branch() {
  if constexpr (false) {
    Z z __attribute__((cleanup(never_defined)));
    Z zd __attribute__((cleanup(never_defined_d)));
  }
}
#endif

int main() {
  two_objects();
  num_cleaned = 0;
  different_routines();
  num_cleaned = 0;
  c_linkage_nonempty();
  num_cleaned = 0;
  in_template<Z>();
  num_cleaned = 0;
  /* In a lambda, and in a lambda with an ellipsis whose conversion to a
     pointer to function produces a routine that expands the body of the
     call operator. */
  auto lambda = [](int) {
    const void *addr;
    {
      Z z __attribute__((cleanup(clean)));
      addr = &z;
    }
    return last_cleaned == addr;
  };
  CHECK(lambda(0) && num_cleaned == 1);
  num_cleaned = 0;
  bool (*fp)(int, ...) = [](int, ...) {
    const void *addr;
    {
      Z z __attribute__((cleanup(clean)));
      addr = &z;
    }
    return last_cleaned == addr;
  };
  CHECK(fp(0, 1) && num_cleaned == 1);
#if __cplusplus >= 201703L
  discarded_branch();
#endif
  return errors;
}
