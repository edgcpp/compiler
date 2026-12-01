//type:fp
//options:--c++20:--c++20 --g++:--c++20 --clang:--ms_c++20
//remark:copy/move functions masked by more constrained ones

// A copy/move constructor or assignment operator that is masked by a more
// constrained one of the same kind is not eligible ([special]/6), so it
// doesn't affect trivial copyability, and it isn't selected to copy or move a
// subobject either.  The pattern is used by libstdc++'s std::optional.

template<typename T> concept Triv = __is_trivially_constructible(T);
template<typename T> concept Yes = true;
template<typename T> concept No = Yes<T> && false;

// "Of the same kind" doesn't consider exception specifications.
template<typename T> struct S {
  S(const S&) noexcept(false) {}
  S(const S&) requires true = default;
};
static_assert(__is_trivially_copyable(S<float>));

template<typename T> struct SA {
  SA& operator=(const SA&) noexcept(false) { return *this; }
  SA& operator=(const SA&) requires true = default;
};
static_assert(__is_trivially_copyable(SA<int>));

// A masked user-provided function of a base or member doesn't make the
// copy/move functions of the enclosing class nontrivial.
template<typename T> struct OB {
  OB(OB&&);
  OB(OB&&) requires Triv<T> = default;
};
static_assert(__is_trivially_copyable(OB<int>));
struct Opt : OB<int> {};
static_assert(__is_trivially_copyable(Opt));
static_assert(__is_trivially_constructible(Opt, Opt&&));
struct OptMem { OB<int> m; };
static_assert(__is_trivially_copyable(OptMem));

template<typename T> struct AB {
  AB& operator=(AB&&);
  AB& operator=(AB&&) requires Triv<T> = default;
};
struct ADer : AB<int> {};
static_assert(__is_trivially_copyable(ADer));
static_assert(__is_trivially_assignable(ADer&, ADer&&));

// Only the move constructor is masked here.
template<typename T> struct MB {
  MB(const MB&);
  MB(MB&&);
  MB(MB&&) requires true = default;
};
struct MDer : MB<int> {};
static_assert(!__is_trivially_copyable(MDer));
static_assert(__is_trivially_constructible(MDer, MDer&&));
static_assert(!__is_trivially_constructible(MDer, const MDer&));

// A more constrained function whose constraints aren't satisfied doesn't mask.
struct NT { NT(NT&&); };
static_assert(!__is_trivially_copyable(OB<NT>));
struct NDer : OB<NT> {};
static_assert(!__is_trivially_copyable(NDer));
static_assert(!__is_trivially_constructible(NDer, NDer&&));

template<typename T> struct N {
  N(const N&) {}
  N(const N&) requires false = default;
};
static_assert(!__is_trivially_copyable(N<int>));
struct NDer2 : N<int> {};
static_assert(!__is_trivially_copyable(NDer2));

// A function whose constraints aren't satisfied is not eligible, even if it
// is more constrained than the others.
template<typename T> struct UA {
  UA& operator=(const UA&);
  UA& operator=(const UA&) requires Yes<T> = default;
  UA& operator=(const UA&) requires No<T>;
  UA& operator=(UA&&) requires No<T>;
};
static_assert(__is_trivially_copyable(UA<int>));

// Neither a deleted function nor one masked by it is eligible, so MD has no
// eligible copy/move function.  GCC and Microsoft don't let a deleted
// function mask another, and Clang treats MD like a class whose copy/move
// functions are all deleted.
template<typename T> struct MD {
  MD(const MD&) {}
  MD(const MD&) requires true = delete;
  MD& operator=(const MD&) = delete;
};
template<typename T> struct MD2 {
  MD2(const MD2&) {}
  MD2(const MD2&) requires true = delete;
  MD2& operator=(const MD2&) = default;
};
#if defined(__clang__)
static_assert(__is_trivially_copyable(MD<int>));
static_assert(__is_trivially_copyable(MD2<int>));
#elif defined(__GNUC__) || defined(_MSC_VER)
static_assert(!__is_trivially_copyable(MD<int>));
static_assert(!__is_trivially_copyable(MD2<int>));
#else
static_assert(!__is_trivially_copyable(MD<int>));
static_assert(__is_trivially_copyable(MD2<int>));
#endif

// The trivial copy constructor of MT is masked by the deleted one, so MT has
// no eligible copy/move function either (except in the GCC, Clang, and
// Microsoft modes, as with MD).
template<typename T> struct MT {
  MT(const MT&) {}
  MT(const MT&) requires Yes<T> = default;
  MT(const MT&) requires Yes<T> && true = delete;
  MT& operator=(const MT&) = delete;
};
#if defined(__clang__) || defined(__GNUC__) || defined(_MSC_VER)
static_assert(__is_trivially_copyable(MT<int>));
#else
static_assert(!__is_trivially_copyable(MT<int>));
#endif

// A base class assignment operator named by a using-declaration is not a
// copy/move assignment operator of the derived class, so UD has no eligible
// copy/move function either (except in Clang mode, as with MD).
template<typename T> struct UB {
  UB& operator=(const UB&) = default;
};
template<typename T> struct UD : UB<T> {
  using UB<T>::operator=;
  UD(const UD&) = delete;
  UD& operator=(const UD&) { return *this; }
  UD& operator=(const UD&) requires true = delete;
};
#if defined(__clang__)
static_assert(__is_trivially_copyable(UD<int>));
#else
static_assert(!__is_trivially_copyable(UD<int>));
#endif

// The copy constructor of TB isn't eligible, so the constructor template is
// selected to copy the base class of TDer.
template<typename T> struct TB {
  TB(const TB&) requires No<T> {}
  template<typename U> TB(const U&) {}
};
struct TDer : TB<int> {};
static_assert(!__is_trivially_constructible(TB<int>, const TB<int>&));
static_assert(!__is_trivially_constructible(TDer, const TDer&));
static_assert(!__is_trivially_copyable(TDer));

// A copy/move constructor can have defaulted parameters after the first.
// Here, such a constructor masks the other one, but it is nontrivial.
template<typename T> struct DP {
  DP(const DP&) {}
  DP(const DP&, int = 0) requires true {}
  DP& operator=(const DP&) = default;
};
static_assert(!__is_trivially_copyable(DP<int>));
template<typename T> struct DM {
  DM(DM&&) {}
  DM(DM&&, int = 0) requires true {}
  DM& operator=(DM&&) = default;
};
static_assert(!__is_trivially_copyable(DM<int>));

// The constraints of constructors and assignment operators that aren't
// copy/move functions are not checked.
template<typename T> struct Inst {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = true;
};
template<typename T> struct UC {
  UC(int) requires Inst<T>::value;
  UC& operator=(int) requires Inst<T>::value;
};
static_assert(__is_trivially_copyable(UC<int>));
