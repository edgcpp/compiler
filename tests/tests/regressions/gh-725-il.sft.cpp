//type:fp
//options:--c++11
//options_all:--il_display --no_il_lower
//require:PARENS_IN_IL 0
//filter:edg-il-filter
//script:edg-first-stage-il
//remark:Parenthesis flag on a dependent template argument pack expansion

namespace value_init_pack {
  template<int... N> void f();

  template<typename... T> void g() {
    // The temporary carries is_parenthesized even without eok_parens.
    f<(T())...>();
  }
}

/* @filter
file-scope constant[kind==tpck_expression]
  type, kind, expr

file-scope expr-node
  type, kind, is_parenthesized

func-scope constant
  type, kind, con, arg_list

func-scope expr-node
  type, kind, operation.kind, operands, constant, orig_template_arg_list
 */
