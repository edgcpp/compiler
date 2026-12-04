//type: fp
//options: --c++20
//remark: Preserve small and large temporaries' destructors on stack growth.

namespace stack_growth {
  template<unsigned... I> struct Indices {};

  template<unsigned... I>
  auto twice(Indices<I...>) -> Indices<I..., (sizeof...(I) + I)...>;

  template<unsigned N>
  struct MakeIndices {
    using type = decltype(twice(typename MakeIndices<N - 1>::type{}));
  };
  template<>
  struct MakeIndices<0> { using type = Indices<0>; };

  template<unsigned Padding = 32>
  struct Guard {
    unsigned& next;
    unsigned id;
    char padding[Padding]{};
    constexpr ~Guard() { if (next == id + 1) --next; }
  };

  template<unsigned... I>
  constexpr bool f(Indices<I...>) {
    unsigned next = sizeof...(I);
    /* All guards live to the end of the same full-expression. */
    ((void)Guard<>{next, I}, ...);
    return next == 0;
  }

  static_assert(f(MakeIndices<8>::type{}));
}

namespace mixed_size_temporaries {
  using stack_growth::Guard;
  using stack_growth::Indices;
  using stack_growth::MakeIndices;

  template<unsigned... I>
  constexpr bool check_destruction_order(Indices<I...>) {
    unsigned next = sizeof...(I) + 2;
    /* Bracket stack growth with separately allocated large temporaries. */
    (void)Guard<4096>{next, 0}, ((void)Guard<>{next, I + 1}, ...),
        (void)Guard<4096>{next, sizeof...(I) + 1};
    return next == 0;
  }

  static_assert(check_destruction_order(MakeIndices<8>::type{}));
}
