//type:rp
//options:--ms_c++17 --microsoft_version 1950
//remark:Clear padding in typedef'd pointees without changing member values.

namespace padding_test {

  struct S {
    char c;
    int i;
  };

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

  void poison(S& s) {
    poison_gap(s.c, s.i);
    poison_tail(s, s.i);
  }

  bool is_clear(const S& s, char c, int i) {
    return s.c == c && s.i == i &&
           gap_is_zero(s.c, s.i) && tail_is_zero(s, s.i);
  }

}

namespace typedef_struct {

  typedef padding_test::S T;

  bool test() {
    T x = {0x12, 0x3456789};
    padding_test::poison(x);
    __builtin_zero_non_value_bits(&x);
    return padding_test::is_clear(x, 0x12, 0x3456789);
  }

}

namespace typedef_array {

  typedef padding_test::S A[2];

  bool test() {
    A a = {{0x12, 0x3456789}, {0x34, 0x56789ab}};
    for (auto& e : a) padding_test::poison(e);
    __builtin_zero_non_value_bits(&a);
    return padding_test::is_clear(a[0], 0x12, 0x3456789) &&
           padding_test::is_clear(a[1], 0x34, 0x56789ab);
  }

}

namespace aligned_struct_member {

  struct O {
    char x;
    padding_test::S inner;
  };

  typedef O T;

  bool test() {
    T o = {0x12, {0x34, 0x56789ab}};
    padding_test::poison_gap(o.x, o.inner);
    padding_test::poison(o.inner);
    __builtin_zero_non_value_bits(&o);
    return o.x == 0x12 &&
           padding_test::gap_is_zero(o.x, o.inner) &&
           padding_test::is_clear(o.inner, 0x34, 0x56789ab);
  }

}

namespace aligned_array_member {

  struct O {
    char x;
    padding_test::S inner[2][2];
    char y;
  };

  typedef O T;

  bool test() {
    T o = {0x12, {{{1, 11}, {2, 12}}, {{3, 13}, {4, 14}}}, 0x22};
    padding_test::poison_gap(o.x, o.inner);
    padding_test::poison_tail(o, o.y);
    for (auto& row : o.inner) {
      for (auto& e : row) padding_test::poison(e);
    }
    __builtin_zero_non_value_bits(&o);
    if (o.x != 0x12 || o.y != 0x22 ||
        !padding_test::gap_is_zero(o.x, o.inner) ||
        !padding_test::tail_is_zero(o, o.y)) {
      return false;
    }
    int n = 1;
    for (const auto& row : o.inner) {
      for (const auto& e : row) {
        if (!padding_test::is_clear(e, static_cast<char>(n), n + 10)) {
          return false;
        }
        ++n;
      }
    }
    return true;
  }

}

int main() {
  return typedef_struct::test() && typedef_array::test() &&
         aligned_struct_member::test() && aligned_array_member::test() ? 0 : 1;
}
