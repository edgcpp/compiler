//type:cp
//options_all:--c++20 --egrep_c_pattern '[(]__T[0-9]+.=.[gh][)]' --egrep_c_count 3
//script:edg-egrep-c
//require:BACK_END_IS_C_GEN_BE 1
//remark:A variable operand of <=> is saved if the other one has side effects
// When <=> is lowered, an operand without side effects (here, a variable) is
// read twice, so it must be saved in a temporary if the other operand might
// change it.  Otherwise, the C compiler could read it once before and once
// after the other operand's side effects.  (The script runs the front end
// without the library headers, so the comparison category types are defined
// here.)

namespace std {
  struct strong_ordering {
    signed char value;
    static const strong_ordering less, equal, equivalent, greater;
  };
  inline constexpr strong_ordering strong_ordering::less{-1},
                                   strong_ordering::equal{0},
                                   strong_ordering::equivalent{0},
                                   strong_ordering::greater{1};
  struct weak_ordering {
    signed char value;
    static const weak_ordering less, equivalent, greater;
  };
  inline constexpr weak_ordering weak_ordering::less{-1},
                                 weak_ordering::equivalent{0},
                                 weak_ordering::greater{1};
  struct partial_ordering {
    signed char value;
    static const partial_ordering less, equivalent, greater, unordered;
  };
  inline constexpr partial_ordering partial_ordering::less{-1},
                                    partial_ordering::equivalent{0},
                                    partial_ordering::greater{1},
                                    partial_ordering::unordered{-127};
}

int g;
int mutate() { g = 0; return 1; }
double h;
double mutate_h() { h = 0; return 1; }

std::strong_ordering f1() { return g <=> mutate(); }
std::strong_ordering f2() { return mutate() <=> g; }
std::partial_ordering f3() { return h <=> mutate_h(); }
std::strong_ordering f4(int i) { return g <=> i; }
