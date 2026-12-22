//type:rp
//options:--ms_c++20 --microsoft_version 1950
//remark:Clear padding in class types, bases, and [[no_unique_address]] members.

namespace padding_test {

  template<typename T, typename U>
  void poison_gap(const T& a, const U& b) {
    auto* begin = const_cast<unsigned char*>(
                    reinterpret_cast<const unsigned char*>(&a) + sizeof(a));
    auto* end = reinterpret_cast<const unsigned char*>(&b);
    for (auto* p = begin; p < end; ++p) *p = 0xff;
  }

  template<typename T, typename U>
  bool gap_is_zero(const T& a, const U& b) {
    auto* begin = reinterpret_cast<const unsigned char*>(&a) + sizeof(a);
    auto* end = reinterpret_cast<const unsigned char*>(&b);
    for (auto* p = begin; p < end; ++p) {
      if (*p != 0) return false;
    }
    return true;
  }

  template<typename Obj, typename Last>
  void poison_tail(Obj& obj, const Last& last) {
    auto* begin = const_cast<unsigned char*>(
                    reinterpret_cast<const unsigned char*>(&last) +
                    sizeof(last));
    auto* end = reinterpret_cast<unsigned char*>(&obj) + sizeof(obj);
    for (auto* p = begin; p < end; ++p) *p = 0xff;
  }

  template<typename Obj, typename Last>
  bool tail_is_zero(const Obj& obj, const Last& last) {
    auto* begin = reinterpret_cast<const unsigned char*>(&last) + sizeof(last);
    auto* end = reinterpret_cast<const unsigned char*>(&obj) + sizeof(obj);
    for (auto* p = begin; p < end; ++p) {
      if (*p != 0) return false;
    }
    return true;
  }

}

namespace class_types {

  class C {
  public:
    char c;
    int i;
  };

  typedef C T;
  typedef C A[2];

  bool test() {
    T x;
    x.c = 0x12;
    x.i = 0x3456789;
    padding_test::poison_gap(x.c, x.i);
    __builtin_zero_non_value_bits(&x);
    if (x.c != 0x12 || x.i != 0x3456789 ||
        !padding_test::gap_is_zero(x.c, x.i)) {
      return false;
    }
    A a;
    a[0].c = 0x12;
    a[0].i = 0x3456789;
    a[1].c = 0x34;
    a[1].i = 0x56789ab;
    for (auto& e : a) padding_test::poison_gap(e.c, e.i);
    __builtin_zero_non_value_bits(&a);
    return a[0].c == 0x12 && a[0].i == 0x3456789 &&
           a[1].c == 0x34 && a[1].i == 0x56789ab &&
           padding_test::gap_is_zero(a[0].c, a[0].i) &&
           padding_test::gap_is_zero(a[1].c, a[1].i);
  }

}

namespace base_tail_padding {

  struct B {
    int i;
    char c;
    B() : i(0), c(0) {}
  };

  struct D : B {
    char x;
  };

  bool test() {
    D d;
    d.i = 0x1234567;
    d.c = 0x12;
    d.x = 0x34;
    padding_test::poison_gap(d.c, d.x);
    padding_test::poison_tail(d, d.x);
    __builtin_zero_non_value_bits(&d);
    return d.i == 0x1234567 && d.c == 0x12 && d.x == 0x34 &&
           padding_test::gap_is_zero(d.c, d.x) &&
           padding_test::tail_is_zero(d, d.x);
  }

}

namespace no_unique_address_tail_padding {

  struct Inner {
    char a;
    int i;
    char c;
    Inner() : a(0), i(0), c(0) {}
  };

  class OuterChar {
  public:
    [[no_unique_address]] Inner in;
    char x;
  };

  struct OuterShort {
    [[no_unique_address]] Inner in;
    short s;
  };

  bool test() {
    OuterChar oc;
    oc.in.a = 0x11;
    oc.in.i = 0x1234567;
    oc.in.c = 0x22;
    oc.x = 0x33;
    padding_test::poison_gap(oc.in.a, oc.in.i);
    padding_test::poison_gap(oc.in.c, oc.x);
    padding_test::poison_tail(oc, oc.x);
    __builtin_zero_non_value_bits(&oc);
    if (oc.in.a != 0x11 || oc.in.i != 0x1234567 ||
        oc.in.c != 0x22 || oc.x != 0x33 ||
        !padding_test::gap_is_zero(oc.in.a, oc.in.i) ||
        !padding_test::gap_is_zero(oc.in.c, oc.x) ||
        !padding_test::tail_is_zero(oc, oc.x)) {
      return false;
    }

    OuterShort os;
    os.in.a = 0x12;
    os.in.i = 0x2345678;
    os.in.c = 0x23;
    os.s = 0x4567;
    padding_test::poison_gap(os.in.a, os.in.i);
    padding_test::poison_gap(os.in.c, os.s);
    padding_test::poison_tail(os, os.s);
    __builtin_zero_non_value_bits(&os);
    return os.in.a == 0x12 && os.in.i == 0x2345678 &&
           os.in.c == 0x23 && os.s == 0x4567 &&
           padding_test::gap_is_zero(os.in.a, os.in.i) &&
           padding_test::gap_is_zero(os.in.c, os.s) &&
           padding_test::tail_is_zero(os, os.s);
  }

}

namespace no_unique_address_in_base_and_array {

  struct Inner {
    int i;
    char c;
    Inner() : i(0), c(0) {}
  };

  struct Base {
    [[no_unique_address]] Inner in;
  };

  struct Derived : Base {
    char y;
  };

  struct Filled {
    [[no_unique_address]] Inner in;
    char x, y, z;
  };

  bool test() {
    Derived d;
    d.in.i = 0x1234567;
    d.in.c = 0x12;
    d.y = 0x34;
    padding_test::poison_gap(d.in.c, d.y);
    padding_test::poison_tail(d, d.y);
    __builtin_zero_non_value_bits(&d);
    if (d.in.i != 0x1234567 || d.in.c != 0x12 || d.y != 0x34 ||
        !padding_test::gap_is_zero(d.in.c, d.y) ||
        !padding_test::tail_is_zero(d, d.y)) {
      return false;
    }

    Filled a[2];
    for (int k = 0; k < 2; ++k) {
      a[k].in.i = 0x1000 + k;
      a[k].in.c = static_cast<char>(0x20 + k);
      a[k].x = static_cast<char>(0x30 + k);
      a[k].y = static_cast<char>(0x40 + k);
      a[k].z = static_cast<char>(0x50 + k);
    }
    __builtin_zero_non_value_bits(&a);
    for (int k = 0; k < 2; ++k) {
      if (a[k].in.i != 0x1000 + k ||
          a[k].in.c != static_cast<char>(0x20 + k) ||
          a[k].x != static_cast<char>(0x30 + k) ||
          a[k].y != static_cast<char>(0x40 + k) ||
          a[k].z != static_cast<char>(0x50 + k)) {
        return false;
      }
    }
    return true;
  }

}

namespace no_unique_address_with_vptr {

  struct Inner {
    virtual int value() const { return 42; }
    char first;
    alignas(void*) char last;
  };

  struct Outer {
    [[no_unique_address]] Inner in;
    char x;
  };

  bool test() {
    Outer o;
    o.in.first = 0x11;
    o.in.last = 0x22;
    o.x = 0x77;
    /* The gap from the last member of Inner to x can contain the vptr. */
    padding_test::poison_gap(o.in.first, o.in.last);
    padding_test::poison_tail(o, o.x);
    __builtin_zero_non_value_bits(&o);
    return o.in.value() == 42 && o.in.first == 0x11 && o.in.last == 0x22 &&
           o.x == 0x77 && padding_test::gap_is_zero(o.in.first, o.in.last) &&
           padding_test::tail_is_zero(o, o.x);
  }

}

namespace no_unique_address_empty {

  struct E {};

  /* Keep the object two bytes even if the leading padding is misplaced. */
  struct alignas(2) Outer {
    [[no_unique_address]] E e1;
    [[no_unique_address]] E e2;
    char c;
  };

  bool test() {
    Outer o;
    auto* bytes = reinterpret_cast<unsigned char*>(&o);
    auto* value = reinterpret_cast<unsigned char*>(&o.c);
    /* Depending on the layout, the padding can precede or follow c. */
    for (auto* p = bytes; p != bytes + sizeof(o); ++p) *p = 0xff;
    o.c = 0x55;
    __builtin_zero_non_value_bits(&o);
    if (o.c != 0x55) return false;
    for (auto* p = bytes; p != bytes + sizeof(o); ++p) {
      if (p != value && *p != 0) return false;
    }
    return true;
  }

}

extern "C" int printf(const char*, ...);

int main() {
  int status = 0;
  auto check = [&status](const char* name, bool passed) {
    if (!passed) {
      printf("FAIL: %s\n", name);
      status = 1;
    }
  };
  check("class_types", class_types::test());
  check("base_tail_padding", base_tail_padding::test());
  check("no_unique_address_tail_padding", no_unique_address_tail_padding::test());
  check("no_unique_address_in_base_and_array",
        no_unique_address_in_base_and_array::test());
  check("no_unique_address_with_vptr", no_unique_address_with_vptr::test());

  // might fail in some configurations due to GH #808
  check("no_unique_address_empty", no_unique_address_empty::test());

  return status;
}
