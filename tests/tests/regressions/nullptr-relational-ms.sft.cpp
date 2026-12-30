//type:fp
//options:--c++20 --microsoft_version 1924:--c++20 --microsoft_version 1925
//remark:Only an explicit <=> can use the old Microsoft nullptr comparison.

namespace std {
  struct strong_equality {};
}

struct A { operator decltype(nullptr)() const; };

template<class T>
constexpr bool has_spaceship = requires(const T& t) { t <=> t; };
static_assert(has_spaceship<A> == (_MSC_VER < 1925));

struct B { B(const A&); };
int operator<=>(const B&, const B&);

bool less(const A& a, const A& b) { return a < b; }
