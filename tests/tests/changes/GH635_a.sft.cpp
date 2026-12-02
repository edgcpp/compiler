//type:fp
//options:--c++23
//options_all:--il_display --no_il_lower
//filter:edg-il-filter
//script:edg-first-stage-il
//remark:IL representation of auto casts to non-class and class types
//
// An auto cast to a non-class type is an eok_cast or eok_bool_cast operation
// with is_auto_cast set.  An auto cast to a class type that is an operand is
// an enk_temp_init node with is_auto_cast set, and its dynamic initialization
// is marked by is_auto_cast too; when it initializes a variable directly,
// only the variable's dynamic initialization is marked.  Casts written with a
// type name are shown for comparison.

struct S { S(int); S(const S&); };
void g(S);
void h(int);

void non_class(int i, bool b, int *p) {
  auto i1 = auto(i);
  auto i2 = auto{i};
  auto b1 = auto(b);
  auto p1 = auto(p);
  auto i3 = int(i);
  h(auto(i));
  h(auto{i});
  h(int{i});
}

void class_type(S s) {
  auto s1 = auto(s);
  auto s2 = auto{s};
  auto s3 = S(s);
  g(auto(s));
  g(auto{s});
  g(S{s});
}

/* @filter
func-scope expr-node[is_functional_notation_cast]
  type, is_brace_notation_cast, is_auto_cast, kind, operation.kind,
  dynamic_init, position.seq
func-scope dynamic-init
  variable, is_explicit_cast, is_braced_initializer, is_auto_cast, kind,
  expression
 */
