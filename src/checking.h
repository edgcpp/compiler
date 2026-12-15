/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

/*

checking.h -- Assertion checking fundamental declarations.

*/

#ifndef EDG_CHECKING_H
#define EDG_CHECKING_H 1

/* Conditionally open the "edg" namespace. */
BEGIN_EDG_NAMESPACE

#if CHECKING
/*lint -sem(assertion_failed, r_no)*/
NORETURN extern void assertion_failed(a_const_char *filename,
                                      int          line_number,
                                      a_const_char *function,
                                      a_const_char *string1,
                                      a_const_char *string2);

/* Macro to test an assertion and generate an internal error if
   the condition is not TRUE.  The macro expands to nothing when checking
   code is not being used. */

/*lint -emacro(774 506, check_assertion)*/
#define check_assertion(test)                                           \
  (((test)) ? (void)0 :                                                 \
    assertion_failed(__FILE__, __LINE__, __EDG_func__,                  \
                     (char *)NULL, (char *)NULL))

/*lint -emacro(774 506, check_assertion_str)*/
#define check_assertion_str(test, string)                               \
  if (!(test))                                                          \
    assertion_failed(__FILE__, __LINE__, __EDG_func__, string, (char *)NULL)

/* Macro that generates an assertion failed internal error.  Intended to
   be used in the else clause of an if statement or the default case of a
   switch statement that is not intended to be reached. */
#define unexpected_condition()                                          \
  assertion_failed(__FILE__, __LINE__, __EDG_func__, (char *)NULL,      \
                   (char *)NULL)

#define unexpected_condition_str(string)                                \
  assertion_failed(__FILE__, __LINE__, __EDG_func__, string, (char *)NULL)

/* Macros that are the same as above except that two strings are provided.
   This is simply done to make it easier to use long strings as arguments. */
/*lint -emacro(774 506, check_assertion_str2)*/
#define check_assertion_str2(test, string1, string2)                    \
  if (!(test))                                                          \
    assertion_failed(__FILE__, __LINE__, __EDG_func__, string1, string2)

#define unexpected_condition_str2(string1, string2)                     \
  assertion_failed(__FILE__, __LINE__, __EDG_func__, string1, string2)
#else /* !CHECKING */
/* Terminate the compilation without a signoff message when encountering an
   unreachable condition. */
NORETURN extern void exit_unrecoverable_compilation();

/* check_assertion must produce a void result. */
#define check_assertion(test) ((void)0)

#define check_assertion_str(test, string) /* Nothing */

#define unexpected_condition() exit_unrecoverable_compilation()

#define unexpected_condition_str(string) exit_unrecoverable_compilation()

#define check_assertion_str2(test, string1, string2) /* Nothing */

#define unexpected_condition_str2(string1, string2) \
  exit_unrecoverable_compilation()

#endif /* CHECKING */

/* Macros that can be used in place of default labels for switch statements
   where it should not be possible to reach the default case (e.g., exhaustive
   coverage via case labels or code structure/assumptions). */
#if CHECK_SWITCH_DEFAULT_UNEXPECTED
/* Check for omitted cases at run-time. */
#define default_is_unexpected() default: unexpected_condition()
#define default_is_unexpected_str(x) default: unexpected_condition_str(x)
#else /* !CHECK_SWITCH_DEFAULT_UNEXPECTED */
/* Enable static analysis detection of missing cases. */
#define default_is_unexpected() /* Nothing */
#define default_is_unexpected_str(x) /* Nothing */
#endif /* CHECK_SWITCH_DEFAULT_UNEXPECTED */

extern void checking_cleanup();

/*
Kinds of optional expensive checks.  Keep expensive_check_configs in
checking.c in the same order.  Call sites use constant-time lookup.
*/
enum an_expensive_check_kind {
  eck_checking_pragmas,
                /* Insert internal checking pragmas to exercise pragma
                   processing. */
  eck_find_pragma_validation,
                /* Verify that each newly attached entity pragma can be
                   found again. */
  eck_class_instantiation,
                /* Verify that a new class template instantiation is not
                   already in the template's instantiation list. */
  eck_base_path_consistency,
                /* Verify derivation paths and their consistency with the
                   class's base class list. */
  eck_member_parent_scope,
                /* Verify parent_scope pointers on entities belonging to
                   a scope. */
  eck_symbol_table,
                /* Track allocated symbols, mark them when their IL memory
                   regions are freed, and validate their translation unit
                   ownership. */
  eck_binary_search_order,
                /* Verify that input elements are ordered before a binary
                   search. */
  eck_temporary_naming_region,
                /* Verify that a named temporary belongs to file scope or
                   an active function memory region. */
  eck_front_end_allocation,
                /* Verify that an allocation returned to front-end storage
                   belongs to the front-end memory region. */
  eck_last
                /* End of the valid check kinds and configuration array
                   size. */
};  /* an_expensive_check_kind */

#if EXPENSIVE_CHECKING && !STANDALONE_UTILITY_PROGRAM

/*
A guard for one optional check.  The counter stack is managed in checking.c;
the guard keeps only whether it owns an enabled checking invocation.
*/
class an_expensive_check_scope {
public:
  explicit an_expensive_check_scope(an_expensive_check_kind kind);
  an_expensive_check_scope(an_expensive_check_scope &&other) noexcept;
  ~an_expensive_check_scope();

  explicit operator bool() const
    { return this->enabled; }

  an_expensive_check_scope(const an_expensive_check_scope&) = delete;
  an_expensive_check_scope &operator=(
                                    const an_expensive_check_scope&) = delete;

private:
  a_boolean     enabled = FALSE;
                        /* TRUE if this guard owns an enabled invocation. */
};  /* an_expensive_check_scope */

extern an_expensive_check_scope f_expensive_checking(
                                                an_expensive_check_kind kind);

/*
Bind the guard for the entire if statement, including its else branch.
*/
#define expensive_checking_scope_decl(kind, line)                         \
  an_expensive_check_scope EDG_CONCAT(expensive_check_scope_, line) =       \
    f_expensive_checking((kind))

#define expensive_checking(kind) expensive_checking_scope_decl(kind, __LINE__)

extern void checking_early_init();

#else /* !(EXPENSIVE_CHECKING && !STANDALONE_UTILITY_PROGRAM) */

INLINE constexpr a_boolean expensive_checking(an_expensive_check_kind)
/*
Expensive checking is absent in this configuration.  Keep the condition a
constant expression so guarded code can be left in ordinary if statements.
*/
{
  return FALSE;
}  /* expensive_checking */

INLINE void checking_early_init() {}

#endif /* EXPENSIVE_CHECKING && !STANDALONE_UTILITY_PROGRAM */

#if !STANDALONE_UTILITY_PROGRAM && (EXPENSIVE_CHECKING || DEBUG)

extern a_boolean disable_expensive_check(a_const_char *name);

#endif /* !STANDALONE_UTILITY_PROGRAM && (EXPENSIVE_CHECKING || DEBUG) */

#if EXPENSIVE_CHECKING_REPORTING && !STANDALONE_UTILITY_PROGRAM

extern void analyze_expensive_checking();

extern void f_tally_expensive_op(uint64_t iterations);

#define tally_expensive_op(n) f_tally_expensive_op((n))

#else /* !(EXPENSIVE_CHECKING_REPORTING && !STANDALONE_UTILITY_PROGRAM) */

#define tally_expensive_op(n) /* Nothing */

#endif /* EXPENSIVE_CHECKING_REPORTING && !STANDALONE_UTILITY_PROGRAM */

/* Conditionally close the "edg" namespace. */
END_EDG_NAMESPACE

#endif /* ifndef EDG_CHECKING_H */

