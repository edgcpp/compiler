//type:fp
//options:--c++17:--c++17
//options_all:-w --il_display --no_il_lowering
//require:CREATE_LEXICAL_TYPEREFS 1
//filter:edg-il-filter
//script:edg-first-stage-il
//remark:IL spelling of collapsed references and reference casts

#if TEST_NUMBER == 1

// The collapsed type records the result. The typeref kind and
// operator_type_arg record the written operator and its base type.
using LVINT = int&;
using RVINT = int&&;

using LVINT_LV = LVINT&;
using LVINT_RV = LVINT(&&);
using RVINT_LV = RVINT&;
using RVINT_RV = RVINT&&;

void cast_aliases(int value)
{
  // Show each value category before and after reading the cast result.
  static_cast<LVINT>(value);
  static_cast<RVINT>(value);
  +static_cast<LVINT>(value);
  +static_cast<RVINT>(value);
}

#elif TEST_NUMBER == 2

void cast_closure()
{
  // The cast expression has the closure type. Its written destination
  // retains decltype(closure), which denotes an rvalue reference.
  auto&& closure = [] {};
  auto&& result = static_cast<decltype(closure)>(closure);
  (void)result;
}

int read_through_cast(int& value)
{
  // The addition reads the cast result. The spelling is retained with
  // orig_lvalue_type while the prvalue has type int.
  using Rvalue = int&&;
  return static_cast<Rvalue&>(value) + 1;
}

#endif

/* @filter
# Follow the alias and cast type links through the spelling wrappers.
file-scope type[kind==tk_integer, int_kind==int]
  kind, int_kind
file-scope type[kind==is_alias]
  source_corresp/name, typeref_type
file-scope type[kind==collapsed_lvalue_reference]
  typeref_type, operator_type_arg, kind
file-scope type[kind==collapsed_rvalue_reference]
  typeref_type, operator_type_arg, kind
file-scope type[kind==reference_cast_type]
  typeref_type, operator_type_arg, kind
file-scope type[kind==is_decltype]
  typeref_type, kind
func-scope expr-node[operation.kind==eok_ref_cast, is_static_cast==TRUE]
  type, orig_lvalue_type, is_lvalue, is_xvalue, is_static_cast,
  operation.kind, is_reference_cast, is_rvalue_reference_cast
*/
