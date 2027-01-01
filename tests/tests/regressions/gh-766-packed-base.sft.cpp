//type:rp
//remark:Packing of promoted base class members
//options:--ms_c++20 --microsoft_version 1950:--c++20 --g++ --gnu_version=150200:--c++20 --clang --clang_version=210000
//options_all:-w
// Promoting a base with reusable tail padding must preserve its packing.
// Aggregate initialization writes the generated fields directly, whereas
// subsequent base member access uses the original base class layout.

template<class T> struct Wrapper { char c; T value; };

template<class T> bool check(T &x) {
  Wrapper<T> wrapper;
  volatile int one = 1;
  return x.c == 'a' && x.i == 0x12345678 && x.d == 'z' &&
         __builtin_offsetof(T, i) == (char *)&x.i - (char *)&x &&
         __builtin_offsetof(T, d) == (char *)&x.d - (char *)&x &&
         sizeof(T) == (char *)(&x + one) - (char *)&x &&
         alignof(T) == (char *)&wrapper.value - (char *)&wrapper;
}

namespace packed1 {
#pragma pack(push, 1)
struct alignas(16) B { char c; int i; };
#pragma pack(pop)
struct D : B { char d; };
D global{{'a', 0x12345678}, 'z'};
}

namespace natural_members {
#pragma pack(push, 1)
struct alignas(16) B { char c; int i; };
#pragma pack(pop)
// Microsoft and GNU modes give long long different field alignments on
// 32-bit targets.  Use explicit alignment for that member so the layouts
// also agree when Microsoft-mode input is lowered to GNU C.
struct D : B { char d; int j; short k; int j2; alignas(8) long long l; };
D global{{'a', 0x12345678}, 'z', 123, 456, 321, 789};
bool check_members(D &x) {
  return check(x) && x.j == 123 && x.k == 456 && x.j2 == 321 && x.l == 789 &&
         __builtin_offsetof(D, j) == (char *)&x.j - (char *)&x &&
         __builtin_offsetof(D, k) == (char *)&x.k - (char *)&x &&
         __builtin_offsetof(D, j2) == (char *)&x.j2 - (char *)&x &&
         __builtin_offsetof(D, l) == (char *)&x.l - (char *)&x;
}
}

namespace packed2 {
#pragma pack(push, 2)
struct alignas(16) B { char c; int i; };
#pragma pack(pop)
struct D : B { char d; };
#pragma pack(push, 4)
struct PackedD : B { char d; };
#pragma pack(pop)
D global{{'a', 0x12345678}, 'z'};
}

// The derived class can also have a stricter pack than the promoted base.
namespace stricter_derived {
#pragma pack(push, 2)
struct alignas(16) B { char c; int i; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; int j; };
#pragma pack(pop)
D global{{'a', 0x12345678}, 'z', 0x76543210};
}

namespace nested {
#pragma pack(push, 1)
struct alignas(16) B { char c; int i; };
#pragma pack(pop)
#pragma pack(push, 2)
struct M : B { char m; };
#pragma pack(pop)
struct D : M { char d; };
D global{{{'a', 0x12345678}, 'm'}, 'z'};
}

namespace explicit_alignment {
#pragma pack(push, 1)
struct alignas(16) B { alignas(4) char c; int i; };
#pragma pack(pop)
struct D : B { char d; };
D global{{'a', 0x12345678}, 'z'};
}

namespace bit_fields {
#pragma pack(push, 1)
struct alignas(16) B {
  char c;
  unsigned a : 3;
  unsigned b : 29;
  int i;
};
#pragma pack(pop)
struct D : B { char d; };
D global{{'a', 5, 0x1234567, 0x12345678}, 'z'};
}

namespace partial_bit_fields {
#pragma pack(push, 2)
struct alignas(16) B {
  char c;
  unsigned a : 3;
  unsigned b : 5;
  int i;
};
#pragma pack(pop)
struct D : B { char d; };
D global{{'a', 5, 17, 0x12345678}, 'z'};
}

// A zero-width bit-field is a boundary, not a container of its own.
// Match its alignment to the pack so GNU C also preserves the base layout.
namespace zero_width {
#pragma pack(push, 2)
struct alignas(16) B { char c; unsigned short : 0; int i; };
#pragma pack(pop)
struct D : B { char d; };
D global{{'a', 0x12345678}, 'z'};

bool check_values() {
  D x{{'a', 0x12345678}, 'z'};
  return check(x) && check(global);
}
}

// A zero-width field can separate two Microsoft allocation containers.
namespace zero_width_containers {
#pragma pack(push, 2)
struct alignas(16) B {
  unsigned short a : 3;
  unsigned short : 0;
  unsigned short b : 5;
  char c;
  int i;
};
#pragma pack(pop)
struct D : B { char d; };
D global{{5, 17, 'a', 0x12345678}, 'z'};

bool check_values() {
  D x{{5, 17, 'a', 0x12345678}, 'z'};
  return check(x) && x.a == 5 && x.b == 17 && check(global) &&
         global.a == 5 && global.b == 17;
}
}

// A non-POD base also exercises tail-padding reuse in GNU and Clang modes.
namespace non_pod {
#pragma pack(push, 1)
struct alignas(16) B {
  char c;
  int i;
  B() : c('a'), i(0x12345678) {}
};
#pragma pack(pop)
struct D : B { char d; };
}

// Skipping an empty first field must not shift a promoted base's address.
namespace initial_empty {
struct E {};
struct Z {};
#pragma pack(push, 1)
struct alignas(16) B : Z {
  [[no_unique_address]] E e;
  E f;
  int x;
};
#pragma pack(pop)
struct P { int p; };
struct D : P, B { char d; };
struct M : B { char m; };
struct Nested : P, M { char d; };
struct Holder { int p; [[no_unique_address]] B b; char d; };
struct MutableHolder {
  int p;
  [[no_unique_address]] mutable B b;
  char d;
};
extern const MutableHolder mutable_holder;
void set_mutable() { mutable_holder.b.x = 123; }
const MutableHolder mutable_holder{};

bool check_mutable(const MutableHolder &obj, const MutableHolder *ptr) {
  obj.b.x = 456;
  ptr->b.x = 789;
  return obj.b.x == 789;
}

template<class T> B *as_base(T *p) { return p; }
template<class T> B &as_base_ref(T &p) { return p; }
template<class T> const B *as_const_base(const T *p) { return p; }

template<class T> bool check_conversion(T &obj) {
  obj.x = 123;
  int calls = 0;
  B &comma_base = (++calls, obj);
  B &&rvalue_base = static_cast<T &&>(obj);
  long expected = __builtin_offsetof(T, x) - __builtin_offsetof(B, x);
  return (char *)as_base(&obj) - (char *)&obj == expected &&
         (char *)&as_base_ref(obj) - (char *)&obj == expected &&
         (const char *)as_const_base(&obj) - (const char *)&obj == expected &&
         (char *)&comma_base - (char *)&obj == expected && calls == 1 &&
         (char *)&rvalue_base - (char *)&obj == expected &&
         as_base(&obj)->x == 123 && as_base_ref(obj).x == 123;
}

bool check() {
  D obj{};
  Nested nested{};
  Holder holder{};
  holder.b.x = 456;
  set_mutable();
  return check_conversion(obj) && check_conversion(nested) &&
         (char *)&holder.b - (char *)&holder ==
                                           __builtin_offsetof(Holder, b) &&
         holder.b.x == 456 && mutable_holder.b.x == 123 &&
         check_mutable(mutable_holder, &mutable_holder);
}
}

int main() {
  packed1::D a{{'a', 0x12345678}, 'z'};
  packed2::D b{{'a', 0x12345678}, 'z'};
  packed2::PackedD c{{'a', 0x12345678}, 'z'};
  nested::D d{{{'a', 0x12345678}, 'm'}, 'z'};
  explicit_alignment::D e{{'a', 0x12345678}, 'z'};
  bit_fields::D f{{'a', 5, 0x1234567, 0x12345678}, 'z'};
  non_pod::D g;
  g.d = 'z';
  stricter_derived::D h{{'a', 0x12345678}, 'z', 0x76543210};
  natural_members::D j{{'a', 0x12345678}, 'z', 123, 456, 321, 789};
  partial_bit_fields::D k{{'a', 5, 17, 0x12345678}, 'z'};
  return !(check(a) && check(packed1::global) &&
           check(b) && check(c) && check(packed2::global) &&
           check(d) && d.m == 'm' && check(nested::global) &&
           nested::global.m == 'm' &&
           check(e) && check(explicit_alignment::global) &&
           check(f) && f.a == 5 && f.b == 0x1234567 &&
           check(bit_fields::global) && bit_fields::global.a == 5 &&
           bit_fields::global.b == 0x1234567 && check(g) &&
           check(h) && h.j == 0x76543210 &&
           __builtin_offsetof(stricter_derived::D, j) ==
                                           (char *)&h.j - (char *)&h &&
           check(stricter_derived::global) &&
           stricter_derived::global.j == 0x76543210 &&
           natural_members::check_members(j) &&
           natural_members::check_members(natural_members::global) &&
           check(k) && k.a == 5 && k.b == 17 &&
           check(partial_bit_fields::global) &&
           partial_bit_fields::global.a == 5 &&
           partial_bit_fields::global.b == 17 && initial_empty::check() &&
           zero_width::check_values() &&
           zero_width_containers::check_values());
}
