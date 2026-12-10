//type:cppbe
//options_all:--c++17
//remark:Preserve collapsed reference spelling outside casts
//filter:sed 's/[[:space:]]*$//'
//match_regex:using\s+LValue\s*=\s*RV\s*&\s*;
//match_regex:typedef\s+RV\s*&\s*Old\s*,\s*&&\s*Another\s*;
//match_regex:RV\s*&\s*field\s*;
//match_regex:RV\s*&\s*leading\(RV\s*&\s*parameter\)
//match_regex:trailing\(RV\s*&\s*parameter\)\s*->\s*RV\s*&
//match_regex:Signature\s*<\s*RV\s*&\s*\(\s*\*\s*\)\s*\(\s*RV\s*&\s*\)\s*>\s*function_pointer\b
//match_regex:int\s*\(\s*&escaped_array\s*\)\s*\[\s*2\s*\]\s*=\s*array\b
//match_regex:Out::R\s*&\s*Out::get\(\)
//match_regex:operator RV\s*&\(\)
//match_regex:using Fn\s*=\s*RV\s*&\s*\(RV\s*&\)
//match_regex:RV\s*&\s*\(&fn_ref\)\(RV\s*&\)
//match_regex:decltype\(\((?:gi|\(gi\))\)\)\s*&&\s*decltype_base\b
//match_regex:sizeof\(RV\s*&\)
//match_regex:\[\]\(RV\s*&\s*p\)\s*->\s*RV\s*&
//match_regex:for \(RV\s*&\s*e\s*:\s*arr\)
//match_regex:catch \(RV\s*&\s*e\)
//match_regex:using\s+R\s*=\s*decltype\(\(?make_ref<\s*F\s*>\s*\(\)\)?\)\s*&
//match_regex:Signature\s*<\s*int\s*&\s*>\s*escaped_closure_arg\b
//match_regex:make_nested_ref<\s*Box\s*<\s*F\s*>\s*::\s*Nested\s*>
//match_regex:Signature\s*<\s*long\s*&\s*>\s*escaped_nested_arg\b

template<class T, class U> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;

using RV = int&&;
using LValue = RV&;
typedef RV &Old, &&Another;
static_assert(same<LValue, int&>);
static_assert(same<Old, int&>);
static_assert(same<Another, int&&>);

// Cover a field and both forms of function return type.
struct S { RV& field; };
RV& leading(RV& parameter) { return parameter; }
auto trailing(RV& parameter) -> RV& { return parameter; }

// Keep the written types inside a function pointer template argument.
template<class T> struct Signature {};
Signature<RV& (*)(RV&)> function_pointer;
static_assert(same<decltype(function_pointer), Signature<int& (*)(int&)>>);

auto make_array_owner() {
  struct Local { int (&&member)[2]; };
  static int array[2];
  return Local{static_cast<int(&&)[2]>(array)};
}

using EscapedArray = decltype(make_array_owner());

void array_fallback(int (&array)[2]) {
  // The IL operand names a block-local class.  The fallback must emit the
  // parentheses and array bound around the declaration's identifier.
  decltype(EscapedArray::member)& escaped_array = array;
  static_assert(same<decltype(escaped_array), int(&)[2]>);
  (void)escaped_array;
}

// A qualified member alias in an out-of-line definition.
struct Out { using R = int&&; R& get(); R& field; };
Out::R& Out::get() { return field; }

// A conversion-type-id.
struct Conv { int v; operator RV&() { return v; } };
int& use_conv(Conv& c) { return c; }

// Function types and a reference to function.
using Fn = RV& (RV&);
static_assert(same<Fn, int& (int&)>);
RV& (&fn_ref)(RV&) = leading;

// A decltype base type and a type-id in an expression.
int gi;
decltype((gi))&& decltype_base = gi;
static_assert(same<decltype(decltype_base), int&>);
static_assert(sizeof(RV&) == sizeof(int));

// Lambda parameters and return types, range-for, and handlers.
int arr[2];
void statements() {
  auto lambda = [](RV& p) -> RV& { return p; };
  for (RV& e : arr) lambda(e);
  try {} catch (RV& e) { (void)e; }
}

// The explicit argument must be complete for substitution to succeed.
template<class F, class = decltype(sizeof(F))> int&& make_ref();

auto make_closure_owner() {
  auto&& closure = [] {};
  using F = decltype(closure)&;
  (void)closure;
  struct Local { using R = decltype(make_ref<F>())&; };
  return Local{};
}

using ClosureOwner = decltype(make_closure_owner());
// Expansion of R here cannot name the closure used by make_ref<F>().
Signature<ClosureOwner::R> escaped_closure_arg;
static_assert(same<decltype(escaped_closure_arg), Signature<int&>>);

// Naming Nested requires a complete, nameable template argument for Box.
template<class F, class = decltype(sizeof(F))>
struct Box { struct Nested {}; };
template<class T> long&& make_nested_ref();

auto make_nested_closure_owner() {
  auto&& closure = [] {};
  using F = decltype(closure)&;
  (void)closure;
  struct Local { using R = decltype(make_nested_ref<Box<F>::Nested>())&; };
  return Local{};
}

using NestedClosureOwner = decltype(make_nested_closure_owner());
Signature<NestedClosureOwner::R> escaped_nested_arg;
static_assert(same<decltype(escaped_nested_arg), Signature<long&>>);
