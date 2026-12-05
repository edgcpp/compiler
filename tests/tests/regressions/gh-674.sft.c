//type:fn
//remark:Statement after a break or return that is diagnosed and adds nothing to the IL
//options:--c11:--c++17
// A statement that is in error and for which nothing is added to the IL left
// the start position recorded for it by "statement" set.  The next statement
// in the block then took its position through a pointer to a local variable
// of a call that had returned (AddressSanitizer: stack-use-after-return).
void f(int x) {
  break;
  x = 1;
  break;
  continue;
}
#ifdef __cplusplus
struct S {
  S(int i) try { } catch (...) {
    return;
    i = 1;
    return;
    ;
  }
};
#endif
