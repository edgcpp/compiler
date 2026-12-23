//type:rp
//remark:Promoted base class members in a packed derived class
//options:--ms_c++20 --microsoft_version 1950:--c++20 --g++ --gnu_version=150200:--c++20 --clang --clang_version=210000
//options_all:-w
// A packed derived class must retain its size and alignment when its base
// members are promoted.  A stricter pack can also require explicit padding
// between promoted members, including in constant aggregate initializers.

template<class T> struct Wrapper { char c; T value; };

template<class T> bool same_layout(T *values) {
  Wrapper<T> wrapper;
  volatile int one = 1;
  long stride = (char *)&values[one] - (char *)&values[0];
  long alignment = (char *)&wrapper.value - (char *)&wrapper;
  return stride == sizeof(T) && alignment == alignof(T) &&
         alignment == __builtin_offsetof(Wrapper<T>, value);
}

namespace original {
struct B { int i; char c; B() : i(123), c('a') {} };
#pragma pack(push, 1)
struct D : B { char d; };
struct Wide : B { char d[4]; };
#pragma pack(pop)
}

namespace aggregate {
struct E {};
#pragma pack(push, 4)
struct B : E { char c; int i; char tail; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; };
#pragma pack(pop)
D global[2] = {{{{}, 'a', 123, 't'}, 'z'},
               {{{}, 'b', 456, 'u'}, 'y'}};
}

#if defined(__GNUC__)
namespace attribute {
using aggregate::B;
struct __attribute__((packed)) D : B { char d; };
D global[2] = {{{{}, 'a', 123, 't'}, 'z'},
               {{{}, 'b', 456, 'u'}, 'y'}};
}
#endif

namespace nested {
using aggregate::B;
#pragma pack(push, 2)
struct M : B { char m[2]; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : M { char d; };
#pragma pack(pop)
D global[2] = {{{{{}, 'a', 123, 't'}, {'m', 'n'}}, 'z'},
               {{{{}, 'b', 456, 'u'}, {'p', 'q'}}, 'y'}};
}

namespace bit_fields {
struct E {};
#pragma pack(push, 2)
struct B : E { char c; unsigned a : 3; unsigned b : 5; int i; char tail; };
#pragma pack(pop)
#pragma pack(push, 4)
struct D : B { char d; };
#pragma pack(pop)
D global[2] = {{{{}, 'a', 5, 17, 123, 't'}, 'z'},
               {{{}, 'b', 6, 18, 456, 'u'}, 'y'}};
}

namespace byte_fields {
struct E {};
#pragma pack(push, 4)
struct B : E { char c; unsigned a : 8; unsigned b : 8; int i; char tail; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; };
#pragma pack(pop)
D global[2] = {{{{}, 'a', 5, 17, 123, 't'}, 'z'},
               {{{}, 'b', 6, 18, 456, 'u'}, 'y'}};
}

// Promoted bit-fields can be the only source of the derived alignment.
namespace bit_field_alignment {
struct E {};
#pragma pack(push, 2)
struct B : E { char c; unsigned short a : 3, b : 5; char tail; };
#pragma pack(pop)
struct D : B { char d; };
D global[2] = {{{{}, 'a', 5, 17, 't'}, 'z'},
               {{{}, 'b', 6, 18, 'u'}, 'y'}};
}

// Promotion can remove inherited alignment without changing the packing.
namespace same_packing_alignment {
struct E {};
#pragma pack(push, 4)
struct alignas(16) B : E { char c; };
struct D : B { char d; };
#pragma pack(pop)
D global[2] = {{{{}, 'a'}, 'z'}, {{{}, 'b'}, 'y'}};
bool check(D *values) {
  return same_layout(values) && values[0].c == 'a' && values[0].d == 'z' &&
         values[1].c == 'b' && values[1].d == 'y';
}
}

// An ordinary braced subobject can end in a non-initializable bit-field.
namespace unnamed_tail_initializer {
// Targets differ on whether an unnamed bit-field contributes alignment.
struct alignas(unsigned) B { char c; unsigned : 8; };
struct Holder { B b; char d; };
Holder global[2] = {{{'a'}, 'z'}, {{'b'}, 'y'}};
bool check(Holder *values) {
  return same_layout(values) && values[0].b.c == 'a' && values[0].d == 'z' &&
         values[1].b.c == 'b' && values[1].d == 'y';
}
}

// An omitted zero-width field must still separate adjacent bit-fields.
namespace zero_width_boundary {
struct E {};
#pragma pack(push, 2)
template<class Zero> struct B : E {
  char c;
  unsigned short a : 3;
  Zero : 0;
  unsigned short b : 5;
  char tail[2];
};
#pragma pack(pop)
#pragma pack(push, 1)
template<class Zero> struct D : B<Zero> { char d; };
#pragma pack(pop)
D<unsigned char> global[2] = {{{{}, 'a', 5, 17, {'t', 'u'}}, 'z'},
                              {{{}, 'b', 6, 18, {'v', 'w'}}, 'y'}};
D<unsigned short> global_short[2] = {{{{}, 'a', 5, 17, {'t', 'u'}}, 'z'},
                                     {{{}, 'b', 6, 18, {'v', 'w'}}, 'y'}};

template<class T> bool check(T *values) {
  return same_layout(values) && values[0].c == 'a' && values[0].a == 5 &&
         values[0].b == 17 && values[0].tail[0] == 't' &&
         values[0].tail[1] == 'u' && values[0].d == 'z' &&
         values[1].c == 'b' && values[1].a == 6 && values[1].b == 18 &&
         values[1].tail[0] == 'v' && values[1].tail[1] == 'w' &&
         values[1].d == 'y' &&
         __builtin_offsetof(T, tail) ==
                                      (char *)&values[0].tail - (char *)values;
}
}

// Skipped zero-width fields can require padding before a low-alignment field.
namespace zero_width_scalar_padding {
struct P { char p; };
struct E {};
struct E2 {};
struct alignas(8) B : E { char c; unsigned : 0; char e; };
struct alignas(8) Consecutive : E2 {
  unsigned : 0;
  char c;
  unsigned : 0;
  unsigned short : 0;
  char e;
};
#pragma pack(push, 1)
template<class Base> struct alignas(16) M : P, Base { char m; };
#pragma pack(pop)
template<class Base> struct D : M<Base> { char d; };
D<B> global[2] = {{{{'p'}, {{}, 'a', 'e'}, 'm'}, 'z'},
                  {{{'q'}, {{}, 'b', 'f'}, 'n'}, 'y'}};
D<Consecutive> consecutive[2] = {{{{'p'}, {{}, 'a', 'e'}, 'm'}, 'z'},
                                {{{'q'}, {{}, 'b', 'f'}, 'n'}, 'y'}};
D<B> partial{{{'r'}, {{}, 'c'}, 'o'}, 'x'};

template<class Base> bool check(D<Base> *values) {
  return same_layout(values) && values[0].p == 'p' && values[0].c == 'a' &&
         values[0].e == 'e' && values[0].m == 'm' && values[0].d == 'z' &&
         values[1].p == 'q' && values[1].c == 'b' && values[1].e == 'f' &&
         values[1].m == 'n' && values[1].d == 'y';
}

bool check_partial(D<B> &value) {
  return same_layout(&value) && value.p == 'r' && value.c == 'c' &&
         value.e == 0 && value.m == 'o' && value.d == 'x';
}
}

// Padding before unnamed bit-fields still needs aggregate initializer slots.
namespace trailing_unnamed {
struct E {};
#pragma pack(push, 4)
struct B : E { int i; char c; unsigned : 0; unsigned : 8; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; };
struct M : B { char m; };
struct Nested : M { char d; };
#pragma pack(pop)
D global[2] = {{{{}, 123, 'a'}, 'z'}, {{{}, 456, 'b'}, 'y'}};
Nested nested{{{{}, 123, 'a'}, 'm'}, 'z'};
}

namespace leading_unnamed {
struct E {};
#pragma pack(push, 4)
struct B : E { unsigned : 8; unsigned : 0; char c; int i; char tail; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; };
#pragma pack(pop)
D global[2] = {{{{}, 'a', 123, 't'}, 'z'},
               {{{}, 'b', 456, 'u'}, 'y'}};
}

namespace only_unnamed {
struct E {};
#pragma pack(push, 4)
struct alignas(16) B : E { unsigned : 8; unsigned : 0; unsigned : 8; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; };
#pragma pack(pop)
D global[2] = {{{{}}, 'z'}, {{{}}, 'y'}};

template<class T> bool check_address(T &obj, long offset) {
  B &ref = obj;
  B *ptr = &obj;
  const B &const_ref = obj;
  int calls = 0;
  B &comma_ref = (++calls, obj);
  B &&rvalue_ref = static_cast<T &&>(obj);
  return (char *)&ref - (char *)&obj == offset &&
         (char *)ptr - (char *)&obj == offset &&
         (const char *)&const_ref - (const char *)&obj == offset &&
         (char *)&comma_ref - (char *)&obj == offset && calls == 1 &&
         (char *)&rvalue_ref - (char *)&obj == offset;
}

struct Prefix { int p; };
#pragma pack(push, 1)
struct Secondary : Prefix, B { char d; };
#pragma pack(pop)
Secondary secondary{};
#if defined(_MSC_VER)
// Microsoft packing does not reduce the alignment of an aligned base.
const long secondary_offset = alignof(B);
#else
// Member offsets account for targets where packing preserves base alignment.
const long secondary_offset = __builtin_offsetof(Secondary, d) -
                                             __builtin_offsetof(D, d);
#endif
}

// Omitted base members need explicit zeros when the braces are suppressed.
namespace partial_initialization {
struct E {};
struct B : E { int i; char c; };
struct Member { int i; int *p; char c; };
struct RichB : E { int i; short values[2]; Member member; char tail; };
#pragma pack(push, 2)
struct M : B { char m[2]; };
#pragma pack(pop)
#pragma pack(push, 1)
struct D : B { char d; };
struct RichD : RichB { char d; };
struct Nested : M { char d; };
#pragma pack(pop)
D global[3] = {{{{}, 123}, 'z'}, {{{}, 456, 'a'}, 'y'}, {{{}}, 'x'}};
RichD rich{{{}, 123}, 'z'};
Nested nested{{{{}, 123}}, 'z'};
Nested full{{{{}, 456, 'a'}, {'m', 'n'}}, 'y'};

bool check(D *values, RichD &rich, Nested &nested) {
  return same_layout(values) && values[0].i == 123 && values[0].c == 0 &&
         values[0].d == 'z' && values[1].i == 456 && values[1].c == 'a' &&
         values[1].d == 'y' && values[2].i == 0 && values[2].c == 0 &&
         values[2].d == 'x' && rich.i == 123 && rich.values[0] == 0 &&
         rich.values[1] == 0 && rich.member.i == 0 && rich.member.p == 0 &&
         rich.member.c == 0 && rich.tail == 0 && rich.d == 'z' &&
         nested.i == 123 && nested.c == 0 && nested.m[0] == 0 &&
         nested.m[1] == 0 && nested.d == 'z';
}
}

// Promoted unnamed fields occupy storage but consume no initializer slots.
namespace no_initializer_slots {
struct E {};
struct E2 {};
struct Prefix { char p; };
#pragma pack(push, 1)
struct alignas(16) B : E { unsigned : 8; };
struct alignas(16) B2 : E2 { unsigned : 8; };
struct alignas(16) M : B {};
struct D : B { char d; };
struct Middle : Prefix, B { char d; };
struct Last : Prefix, B {};
struct Two : B, B2 { char d; };
struct Nested : M { char d; };
#pragma pack(pop)
// Keep ordinary member alignment independent of base class packing rules.
struct Holder { int p; [[no_unique_address]] B b; char d; };
D global[2] = {{{{}}, 'z'}, {{{}}, 'y'}};
Middle middle{{'p'}, {{}}, 'z'};
Last last{{'p'}, {{}}};
Two two{{{}}, {{}}, 'z'};
Nested nested{{{{}}}, 'z'};
Holder holder{123, {{}}, 'z'};

bool check(D *values, Middle &middle, Last &last, Two &two,
           Nested &nested, Holder &holder) {
  return same_layout(values) && values[0].d == 'z' && values[1].d == 'y' &&
         middle.p == 'p' && middle.d == 'z' && last.p == 'p' &&
         two.d == 'z' && nested.d == 'z' && same_layout(&holder) &&
         holder.p == 123 && holder.d == 'z';
}
}

// An intermediate packed base can place a naturally aligned base off-center.
namespace intermediate_packing {
struct P { char p; };
struct E {};
struct AggregateB : E { char c; int i; char tail; };
struct B { int i; char c; B() : i(123), c('a') {} };
struct LeadingB {
  char c;
  int i;
  char tail;
  LeadingB() : c('a'), i(123), tail('t') {}
};
struct AlignedB {
  char c;
  alignas(8) int i;
  char tail;
  AlignedB() : c('a'), i(123), tail('t') {}
};
#pragma pack(push, 1)
template<class Base> struct alignas(16) M : P, Base { char m; };
#pragma pack(pop)
template<class Base> struct D : M<Base> { char d; };
D<B> global;
D<LeadingB> leading;
D<AlignedB> aligned;
D<AggregateB> aggregate{{{'p'}, {{}, 'a', 123, 't'}, 'm'}, 'z'};

template<class Base> bool check(D<Base> &x) {
  x.p = 'p';
  x.m = 'm';
  x.d = 'z';
  Wrapper<D<Base>> wrapper;
  volatile int one = 1;
  // Base placement also depends on the target's packing rules.
  const long base_offset = __builtin_offsetof(D<Base>, i) -
                                             __builtin_offsetof(Base, i);
  return x.p == 'p' && x.i == 123 && x.c == 'a' && x.m == 'm' &&
         x.d == 'z' &&
         (char *)static_cast<Base *>(&x) - (char *)&x == base_offset &&
         (char *)(&x + one) - (char *)&x == sizeof(x) &&
         (char *)&wrapper.value - (char *)&wrapper == alignof(D<Base>);
}
}

template<class T> bool values_match(T *values) {
  return values[0].c == 'a' && values[0].i == 123 &&
         values[0].tail == 't' && values[0].d == 'z' &&
         values[1].c == 'b' && values[1].i == 456 &&
         values[1].tail == 'u' && values[1].d == 'y';
}

int main() {
  original::D a[2] = {{original::B()}, {original::B()}};
  original::Wide wide[2] = {{original::B(), {'a', 'b', 'c', 'd'}},
                            {original::B(), {'e', 'f', 'g', 'h'}}};
  aggregate::D b[2] = {{{{}, 'a', 123, 't'}, 'z'},
                       {{{}, 'b', 456, 'u'}, 'y'}};
#if defined(__GNUC__)
  attribute::D c[2] = {{{{}, 'a', 123, 't'}, 'z'},
                       {{{}, 'b', 456, 'u'}, 'y'}};
#endif
  nested::D d[2] = {{{{{}, 'a', 123, 't'}, {'m', 'n'}}, 'z'},
                    {{{{}, 'b', 456, 'u'}, {'p', 'q'}}, 'y'}};
  bit_fields::D bits[2] = {{{{}, 'a', 5, 17, 123, 't'}, 'z'},
                           {{{}, 'b', 6, 18, 456, 'u'}, 'y'}};
  byte_fields::D bytes[2] = {{{{}, 'a', 5, 17, 123, 't'}, 'z'},
                             {{{}, 'b', 6, 18, 456, 'u'}, 'y'}};
  bit_field_alignment::D aligned[2] = {{{{}, 'a', 5, 17, 't'}, 'z'},
                                      {{{}, 'b', 6, 18, 'u'}, 'y'}};
  same_packing_alignment::D same_packing[2] = {
                                    {{{}, 'a'}, 'z'}, {{{}, 'b'}, 'y'}};
  unnamed_tail_initializer::Holder unnamed_tail[2] = {
                                    {{'a'}, 'z'}, {{'b'}, 'y'}};
  trailing_unnamed::D trailing[2] = {{{{}, 123, 'a'}, 'z'},
                                    {{{}, 456, 'b'}, 'y'}};
  leading_unnamed::D leading[2] = {{{{}, 'a', 123, 't'}, 'z'},
                                  {{{}, 'b', 456, 'u'}, 'y'}};
  only_unnamed::D unnamed[2] = {{{{}}, 'z'}, {{{}}, 'y'}};
  only_unnamed::Secondary secondary{};
  zero_width_boundary::D<unsigned char> separated[2] = {
                    {{{}, 'a', 5, 17, {'t', 'u'}}, 'z'},
                    {{{}, 'b', 6, 18, {'v', 'w'}}, 'y'}};
  zero_width_boundary::D<unsigned short> separated_short[2] = {
                    {{{}, 'a', 5, 17, {'t', 'u'}}, 'z'},
                    {{{}, 'b', 6, 18, {'v', 'w'}}, 'y'}};
  zero_width_scalar_padding::D<zero_width_scalar_padding::B> scalar_gap[2] = {
                    {{{'p'}, {{}, 'a', 'e'}, 'm'}, 'z'},
                    {{{'q'}, {{}, 'b', 'f'}, 'n'}, 'y'}};
  zero_width_scalar_padding::D<zero_width_scalar_padding::Consecutive>
      consecutive_gaps[2] = {{{{'p'}, {{}, 'a', 'e'}, 'm'}, 'z'},
                             {{{'q'}, {{}, 'b', 'f'}, 'n'}, 'y'}};
  zero_width_scalar_padding::D<zero_width_scalar_padding::B> partial_gap{
                                   {{'r'}, {{}, 'c'}, 'o'}, 'x'};
  partial_initialization::D partial[3] = {
                     {{{}, 123}, 'z'}, {{{}, 456, 'a'}, 'y'}, {{{}}, 'x'}};
  partial_initialization::RichD rich{{{}, 123}, 'z'};
  partial_initialization::Nested partial_nested{{{{}, 123}}, 'z'};
  no_initializer_slots::D no_slots[2] = {{{{}}, 'z'}, {{{}}, 'y'}};
  no_initializer_slots::Middle middle{{'p'}, {{}}, 'z'};
  no_initializer_slots::Last last{{'p'}, {{}}};
  no_initializer_slots::Two two{{{}}, {{}}, 'z'};
  no_initializer_slots::Nested no_slots_nested{{{{}}}, 'z'};
  no_initializer_slots::Holder holder{123, {{}}, 'z'};
  intermediate_packing::D<intermediate_packing::B> intermediate;
  intermediate_packing::D<intermediate_packing::LeadingB> intermediate_leading;
  intermediate_packing::D<intermediate_packing::AlignedB> intermediate_aligned;
  intermediate_packing::D<intermediate_packing::AggregateB> intermediate_aggr{
                                {{'p'}, {{}, 'a', 123, 't'}, 'm'}, 'z'};
  return !(same_layout(a) && a[0].i == 123 && a[1].c == 'a' &&
           same_layout(wide) && wide[0].d[3] == 'd' && wide[1].i == 123 &&
           same_layout(b) && values_match(b) &&
           same_layout(aggregate::global) && values_match(aggregate::global) &&
#if defined(__GNUC__)
           same_layout(c) && values_match(c) &&
           same_layout(attribute::global) && values_match(attribute::global) &&
#endif
           same_layout(d) && values_match(d) &&
           same_layout(nested::global) && values_match(nested::global) &&
           d[0].m[1] == 'n' && nested::global[1].m[1] == 'q' &&
           same_layout(bits) && values_match(bits) && bits[0].b == 17 &&
           same_layout(bit_fields::global) &&
           values_match(bit_fields::global) &&
           bit_fields::global[1].b == 18 &&
           same_layout(bytes) && values_match(bytes) && bytes[0].b == 17 &&
           same_layout(byte_fields::global) &&
           values_match(byte_fields::global) &&
           byte_fields::global[1].b == 18 &&
           same_layout(aligned) && aligned[0].a == 5 && aligned[1].b == 18 &&
           same_layout(bit_field_alignment::global) &&
           bit_field_alignment::global[0].tail == 't' &&
           bit_field_alignment::global[1].d == 'y' &&
           same_packing_alignment::check(same_packing) &&
           same_packing_alignment::check(same_packing_alignment::global) &&
           unnamed_tail_initializer::check(unnamed_tail) &&
           unnamed_tail_initializer::check(unnamed_tail_initializer::global) &&
           same_layout(trailing) && trailing[0].i == 123 &&
           trailing[0].c == 'a' && trailing[0].d == 'z' &&
           trailing[1].i == 456 && trailing[1].d == 'y' &&
           same_layout(trailing_unnamed::global) &&
           trailing_unnamed::global[0].d == 'z' &&
           trailing_unnamed::global[1].c == 'b' &&
           trailing_unnamed::global[1].d == 'y' &&
           trailing_unnamed::nested.i == 123 &&
           trailing_unnamed::nested.m == 'm' &&
           trailing_unnamed::nested.d == 'z' &&
           same_layout(leading) && values_match(leading) &&
           same_layout(leading_unnamed::global) &&
           values_match(leading_unnamed::global) &&
           same_layout(unnamed) && unnamed[0].d == 'z' && unnamed[1].d == 'y' &&
           same_layout(only_unnamed::global) &&
           only_unnamed::global[0].d == 'z' &&
           only_unnamed::global[1].d == 'y' &&
           only_unnamed::check_address(unnamed[0], 0) &&
           only_unnamed::check_address(only_unnamed::global[1], 0) &&
           only_unnamed::check_address(secondary,
                                       only_unnamed::secondary_offset) &&
           only_unnamed::check_address(only_unnamed::secondary,
                                       only_unnamed::secondary_offset) &&
           zero_width_boundary::check(separated) &&
           zero_width_boundary::check(zero_width_boundary::global) &&
           zero_width_boundary::check(separated_short) &&
           zero_width_boundary::check(zero_width_boundary::global_short) &&
           zero_width_scalar_padding::check(scalar_gap) &&
           zero_width_scalar_padding::check(consecutive_gaps) &&
           zero_width_scalar_padding::check_partial(partial_gap) &&
           zero_width_scalar_padding::check_partial(
                                      zero_width_scalar_padding::partial) &&
           zero_width_scalar_padding::check(
                                      zero_width_scalar_padding::global) &&
           zero_width_scalar_padding::check(
                                    zero_width_scalar_padding::consecutive) &&
           partial_initialization::check(partial, rich, partial_nested) &&
           partial_initialization::check(partial_initialization::global,
                                        partial_initialization::rich,
                                        partial_initialization::nested) &&
           partial_initialization::full.i == 456 &&
           partial_initialization::full.c == 'a' &&
           partial_initialization::full.m[0] == 'm' &&
           partial_initialization::full.m[1] == 'n' &&
           partial_initialization::full.d == 'y' &&
           no_initializer_slots::check(no_slots, middle, last, two,
                                       no_slots_nested, holder) &&
           no_initializer_slots::check(no_initializer_slots::global,
                                       no_initializer_slots::middle,
                                       no_initializer_slots::last,
                                       no_initializer_slots::two,
                                       no_initializer_slots::nested,
                                       no_initializer_slots::holder) &&
           intermediate_packing::check(intermediate) &&
           intermediate_packing::check(intermediate_leading) &&
           intermediate_packing::check(intermediate_aligned) &&
           intermediate_packing::check(intermediate_aggr) &&
           intermediate_packing::check(intermediate_packing::global) &&
           intermediate_packing::check(intermediate_packing::leading) &&
           intermediate_packing::check(intermediate_packing::aligned) &&
           intermediate_packing::check(intermediate_packing::aggregate));
}
