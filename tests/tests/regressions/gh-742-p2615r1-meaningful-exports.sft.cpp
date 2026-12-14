//type:fp
//options:--c++20
//remark:Exported declarations need not introduce names (P2615R1)

export module m;
namespace n {}
export {}
export static_assert(true);
export ;
export using namespace n;
export {
  static_assert(sizeof(int) > 0);
}
