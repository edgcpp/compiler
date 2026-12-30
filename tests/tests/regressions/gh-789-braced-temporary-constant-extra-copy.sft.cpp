//type:fp
//options:--c++20:--c++17
//options_all:--il_display
//filter:edg-il-filter
//remark:All-zero braced temporaries use no static copy in the lowered IL
//match_regex:storage_class:\s+sc_auto
//match_regex:\A(?![\s\S]*local-static-variable-init)
//
// In the lowered IL, a braced temporary with an all-zero value, e.g., the one
// in "return S{};", was initialized by copying a function-scope static
// constant (a local-static-variable-init entry) into an automatic temporary.
// It is now zero-initialized, as for "return S();": each temporary is an
// automatic variable with initk_zero (or, for an argument or an assignment
// source, zeroed by code), and no local static is initialized.  The runtime
// test gh-789-braced-temporary-constant-extra-copy-run.sft.cpp checks
// the values.

struct S { unsigned char data[512]; };
struct P { int a, b; };

void use(S);
S g;

S ret_braced() { return S{}; }
S ret_list() { return {}; }
S ret_nested() { return S{{}}; }
S ret_paren() { return S(); }
P ret_p() { return P{}; }
P ret_p00() { return P{0, 0}; }
void arg() { use(S{}); }
void assign() { g = S{}; }

/* @filter
func-scope variable
  type, storage_class, init_kind
func-scope local-static-variable-init
  init_kind, constant
 */
