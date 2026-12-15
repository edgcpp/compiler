//type:rp
//options:--ms_c++17 --microsoft_version 1950
//remark:Clear bit-field padding without changing named bit-fields.

namespace bit_field_padding {

  class SingleByte {
  public:
    unsigned char   : 1;
    unsigned char a : 2;
    unsigned char   : 2;
    unsigned char b : 2;
  };

  class MultipleBytes {
  public:
    unsigned int a : 3;
    unsigned int   : 19;
    unsigned int b : 5;
  };

  template<typename T>
  bool test() {
    T actual, expected;
    auto* bytes = reinterpret_cast<unsigned char*>(&actual);
    auto* expected_bytes = reinterpret_cast<unsigned char*>(&expected);
    for (decltype(sizeof(T)) i = 0; i < sizeof(T); ++i) {
      bytes[i] = 0xff;
      expected_bytes[i] = 0;
    }
    actual.a = expected.a = 1;
    actual.b = expected.b = 2;
    __builtin_zero_non_value_bits(&actual);
    bool matches = actual.a == 1 && actual.b == 2;
    for (decltype(sizeof(T)) i = 0; i < sizeof(T); ++i) {
      matches &= bytes[i] == expected_bytes[i];
    }
    return matches;
  }

}

int main() {
  return bit_field_padding::test<bit_field_padding::SingleByte>() &&
         bit_field_padding::test<bit_field_padding::MultipleBytes>() ? 0 : 1;
}
