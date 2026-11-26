//type:fp
//options:--c++26
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//script:edg-first-stage-il
//remark:[GH #216] IL for destructuring expansion statements.

namespace destructuring
{
  struct S { int a; long b; };

  void f()
  {
    template for (auto x : S{1, 2})
    { }
  }
}

/* @filter
func-scope statement[kind==stmk_block || kind==stmk_decl || kind==stmk_init]
  position.seq, end_position.seq, next, statements, kind, compiler_generated,
  entities, dynamic_init, end_of_block_reachable
func-scope statement[kind==stmk_expansion_statement]
  position.seq, position.column, end_position.seq, end_position.column,
  next, kind, statement, iterator, expansion_scope, iterator_scope,
  initializer_is_list, initializer, expanded_statement
func-scope variable
  source_corresp/name, source_corresp/decl_position.seq, type, declared_type,
  compiler_generated, is_enhanced_for_iterator, is_expansion_iterator,
  is_synthesized_expn_var, is_prototype_instantiation, init_kind, dynamic
func-scope dynamic-init
  variable, kind, constant, expression
func-scope expr-node
  type, next, is_lvalue, is_xvalue, is_functional_notation_cast,
  is_brace_notation_cast, compiler_generated, kind, constant, operands,
  field, dynamic_init, source.type, operation.kind, expr_range, position.seq
 */
