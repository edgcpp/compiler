export module foo;

/* An importing translation unit must see the form of the initialization that
   the source declaration used.  In particular, a copy-initialization whose
   expression starts with a parenthesis must not be read as a parenthesized
   direct-initialization of just the parenthesized part. */
export constexpr int a_copy = (1 + 2) * 3;
export constexpr int b_plain = 9;
export constexpr int c_paren(7);
export constexpr int d_directlist{5};
export constexpr int e_copylist = {3};
export constexpr int f_parens = (9);

constexpr int larger(int a, int b) { return a > b ? a : b; }

/* A comma inside a parenthesized or braced initializer is part of the
   initializer. */
export constexpr int g_call(larger(1, 2));
export constexpr int h_list[3] = {1, 2, 3,};
export constexpr int i_list[3]{4, 5, 6,};
export constexpr int j_first = 1, j_second = j_first + 1;

/* Variables with a deduced type. */
export constexpr auto k_auto = (2 + 3) * 4;
export constexpr auto l_auto{6};
export constexpr auto m_auto(7);

struct Point { int x, y; };
export constexpr Point p_paren(5, 6);
export constexpr Point p_list = {1, 2};

/* A class with an explicit default constructor cannot be
   copy-list-initialized, so this variable must keep its
   direct-list-initialization. */
struct Explicit {
  int value;
  explicit Explicit() = default;
};
export constexpr Explicit e_directlist{};
