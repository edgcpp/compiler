//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

template <typename T, typename U>
struct Same { static const bool value = false; };
template <typename T>
struct Same<T, T> { static const bool value = true; };

/* Copy-initialization whose expression starts with a parenthesis. */
static_assert(a_copy == 9, "a_copy is (1 + 2) * 3");
static_assert(f_parens == 9, "f_parens is (9)");
static_assert(k_auto == 20, "k_auto is (2 + 3) * 4");

/* Direct-initialization with parentheses. */
static_assert(c_paren == 7, "c_paren is (7)");
static_assert(m_auto == 7, "m_auto is (7)");

/* List-initialization. */
static_assert(d_directlist == 5, "d_directlist is {5}");
static_assert(e_copylist == 3, "e_copylist is = {3}");
static_assert(l_auto == 6, "l_auto is {6}");
static_assert(Same<decltype(l_auto), const int>::value,
              "l_auto has type const int");

/* Commas inside an initializer, and a second declarator. */
static_assert(b_plain + g_call == 11, "b_plain and g_call");
static_assert(h_list[1] == 2 && i_list[2] == 6, "h_list and i_list");
static_assert(j_second == 2, "j_second is j_first + 1");

/* Class types. */
static_assert(p_paren.y == 6 && p_list.x == 1, "p_paren and p_list");
static_assert(e_directlist.value == 0, "e_directlist is Explicit{}");

int main() { return 0; }
