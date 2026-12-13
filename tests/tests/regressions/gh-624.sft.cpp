//type:fp
//options_all:--c++11 --g++ --gnu_version=150000 --no_exceptions --il_display
//require:DO_IL_LOWERING 1
//require:IA64_ABI 1
//filter:edg-il-filter
//remark:Argument types in lowered calls of __cxa_[thread_]atexit

// The lowered call that registers the destruction of a static object passed
// &__dso_handle (a void**) to the void* parameter of __cxa_atexit and
// __cxa_thread_atexit without a conversion, and, for a thread_local object,
// whose address is not a constant, also passed the S* object pointer
// unconverted.  Back ends that check the argument types of calls in the IL
// rejected the call.  Each argument must be converted to void*.

struct S { ~S(); };

void f() {
  static S st_obj;          // __cxa_atexit
}

void g() {
  thread_local S tl_obj;    // __cxa_thread_atexit, non-constant address
}

/* @filter
func-scope expr-node[kind==enk_routine || kind==enk_constant]
  type, next, kind, routine, constant
func-scope expr-node[operation.kind==eok_call]
  type, kind, operation.kind, operands
func-scope expr-node[compiler_generated==TRUE, operation.type_kind==tk_pointer]
  type, next, operation.kind, operands
func-scope expr-node[variable]
  type, next, variable
*/
