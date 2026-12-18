struct C {
  int m;
  constexpr operator short() const { return 2; }
  explicit constexpr operator int() const { return 7; }
};
