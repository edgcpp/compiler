//type:fp
//options:--c++20
//remark:Two std::nullptr_t operands support equality but not ordering.

template<class T>
constexpr bool equality_only =
  requires(const T& a, const T& b) { a == b; a != b; } &&
  !requires(const T& t) { t < t; } &&
  !requires(const T& t) { t <= t; } &&
  !requires(const T& t) { t > t; } &&
  !requires(const T& t) { t >= t; };

static_assert(equality_only<decltype(nullptr)>);

struct Null {
  operator decltype(nullptr)() const;
};

static_assert(equality_only<Null>);

struct Number {
  operator decltype(nullptr)() const;
  operator int() const;
};

// Only the conversion to int should participate in ordering.
bool less(Number a, Number b) { return a < b; }
