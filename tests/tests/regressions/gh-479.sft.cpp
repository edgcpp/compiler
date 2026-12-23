//type:rp
//remark:Offsets of derived class members after a reduced-size base class
//options:--c++11 --g++ --gnu_version=150200:--c++20 --clang --clang_version=210000:--ms_c++20 --microsoft_version 1950
// A base class whose alignment requirement leaves padding at the end of the
// base class subobject must have that padding accounted for when IL lowering
// places the members of a derived class.  The offset of "d" in the lowered
// code must match the offset computed by the front end.

struct B { alignas(16) char c; };
struct D : B { char d; };

#pragma pack(push, 8)
struct PB { alignas(16) char c; };
struct PD : PB { char d; };
#pragma pack(pop)

// The smaller packing alignment also exercises the reduction on 32-bit
// targets, where pack(8) does not reduce the size of the base subobject.
#pragma pack(push, 4)
struct P4B { alignas(16) char c; };
struct P4D : P4B { char d; };
#pragma pack(pop)

int main() {
  D x;
  PD y;
  P4D z;
  long fe_offset = __builtin_offsetof(D, d);  // Front end's layout.
  long be_offset = (char *)&x.d - (char *)&x;  // Lowered C's layout.
  long packed_fe_offset = __builtin_offsetof(PD, d);
  long packed_be_offset = (char *)&y.d - (char *)&y;
  long packed4_fe_offset = __builtin_offsetof(P4D, d);
  long packed4_be_offset = (char *)&z.d - (char *)&z;
  return fe_offset != be_offset || packed_fe_offset != packed_be_offset ||
         packed4_fe_offset != packed4_be_offset;
}
