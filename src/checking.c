/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

/*

checking.c -- Optional expensive checks and deterministic work-count alarms.

*/

#include "fe_common.h"

#ifdef PCH_PRAGMA_GUARD
#pragma hdrstop
#endif /* ifdef PCH_PRAGMA_GUARD */

#include "direct_allocator.h"

BEGIN_EDG_NAMESPACE

#if !STANDALONE_UTILITY_PROGRAM && (EXPENSIVE_CHECKING || DEBUG)
#if EXPENSIVE_CHECKING_REPORTING

namespace {

/*
A count or work ratio formatted with commas in expensive check reports.
*/
struct an_expensive_check_number {
  an_expensive_check_number(uint64_t number, uint64_t calls = 0)
    : value(number), divisor(calls)
    {}
  uint64_t      value;   /* The operation or invocation count. */
  uint64_t      divisor;
                        /* Zero for a count; otherwise, the invocation count
                           used to calculate average work per call. */
};  /* an_expensive_check_number */

}  /* namespace */

namespace detail {

template<>
struct Is_trivially_destructible_edg_impl<an_expensive_check_kind> :
                                                Integral_constant<bool, true> {
};  /* Is_trivially_destructible_edg_impl */

/*
Format counts and two-decimal work ratios with comma grouping, without changing
the general number formatters.
*/
template<>
struct String_formatter<an_expensive_check_number> {
  static INLINE size_t size_hint_of(an_expensive_check_number number);

  template<typename a_Dyn_array>
  static INLINE void append_into(a_Dyn_array               &underlying_array,
                                 an_expensive_check_number number,
                                 size_t                    size_hint);
};  /* String_formatter */


size_t String_formatter<an_expensive_check_number>::size_hint_of(
                                              an_expensive_check_number number)
/*
Estimate the width needed to format number, including room for comma grouping.
For ratios, the general double formatter's estimate also covers two decimals.
*/
{
  size_t width = number.divisor == 0 ?
                         String_formatter<uint64_t>::size_hint_of(number.value)
                 : String_formatter<double>::size_hint_of(
                              (double)number.value / (double)number.divisor);

  return width + (width - 1) / 3;
}  /* String_formatter::size_hint_of */


template<typename a_Dyn_array>
void String_formatter<an_expensive_check_number>::append_into(
                                   a_Dyn_array               &underlying_array,
                                   an_expensive_check_number number,
                                   ARG_UNUSED size_t         size_hint)
/*
Append number with comma grouping to underlying_array.  Counts are printed as
integers and ratios with two fractional digits.  size_hint is unused because
the delegated formatters require the width before comma grouping.
*/
{
  size_t start = underlying_array.length();
  size_t digits = 0;

  if (number.divisor == 0) {
    size_t width = String_formatter<uint64_t>::size_hint_of(number.value);

    String_formatter<uint64_t>::append_into(underlying_array, number.value,
                                             width);
  } else {
    double ratio = (double)number.value / (double)number.divisor;

    append_using_c_formatting("%.2f", underlying_array,
                              String_formatter<double>::size_hint_of(ratio),
                              ratio);
  }  /* if */
  while (start + digits < underlying_array.length() &&
         underlying_array[start + digits] >= '0' &&
         underlying_array[start + digits] <= '9') {
    ++digits;
  }  /* while */
  while (digits > 3) {
    digits -= 3;
    underlying_array.insert(start + digits, ',');
  }  /* while */
}  /* String_formatter::append_into */

}  /* namespace detail */

#endif /* EXPENSIVE_CHECKING_REPORTING */

namespace {

/*
Configuration indexed by an_expensive_check_kind.  Each entry supplies the
name, alarm ratio, and minimum iteration count.  All entries remain present
when a build omits an individual check.
*/
struct an_expensive_check_config {
  a_const_char  *name;
                        /* Name used by command-line options and alarms. */
  uint64_t      alarm_ratio;
                        /* Minimum average work per invocation for an alarm. */
  uint64_t      alarm_iterations;
                        /* Minimum total counted work for an alarm. */
};  /* an_expensive_check_config */

static const an_expensive_check_config expensive_check_configs[] = {
  {"checking_pragmas",           1,   200000},
  {"find_pragma_validation",  1000,  1000000},
  {"class_instantiation",      500,   500000},
  {"base_path_consistency",    300,   100000},
  {"member_parent_scope",     2000, 10000000},
  {"symbol_table",             300,  1000000},
  {"binary_search_order",     3000,  1000000},
  {"temporary_naming_region", 1000,  1000000},
  {"front_end_allocation",    1000,  1000000}
};

static_assert(sizeof(expensive_check_configs) /
                sizeof(expensive_check_configs[0]) == eck_last,
              "missing expensive check configuration");

#if EXPENSIVE_CHECKING

/*
Per-compilation enable state and work totals.  Alarm policy is kept in the
configuration array and evaluated separately from counting.
*/
struct an_expensive_check {
  a_boolean     disabled = FALSE;
                        /* TRUE if explicitly disabled for this compilation. */
#if EXPENSIVE_CHECKING_REPORTING
  uint64_t      calls = 0;
                        /* Number of invocations with counting enabled. */
  uint64_t      iterations = 0;
                        /* Total counted work across those invocations. */
#endif /* EXPENSIVE_CHECKING_REPORTING */
};  /* an_expensive_check */

STATIC_THREAD an_expensive_check
                expensive_checks[eck_last];
                        /* State indexed directly by check kind.  No pointers
                           into compilation storage are kept here. */

#if EXPENSIVE_CHECKING_REPORTING

using an_expensive_check_stack =
                         Dyn_array<an_expensive_check_kind, Direct_allocator>;
                        /* The type for the stack of active check kinds.
                           Direct allocation avoids dependencies on front-end
                           memory management, allowing expensive checks to be
                           used within memory management itself. */

STATIC_THREAD an_expensive_check_stack
                *expensive_checking_stack;
                        /* Active checks, with the innermost check last.
                           Storage survives memory-region cleanup and is
                           released by checking_cleanup. */

#endif /* EXPENSIVE_CHECKING_REPORTING */
#endif /* EXPENSIVE_CHECKING */

}  /* namespace */

#if EXPENSIVE_CHECKING

void checking_early_init()
/*
Initialize the counter stack and reset enabled states and work totals for
a new compilation.
*/
{
#if EXPENSIVE_CHECKING_REPORTING
  expensive_checking_stack = new_direct<an_expensive_check_stack>();
#endif /* EXPENSIVE_CHECKING_REPORTING */
  for (int i = 0; i < eck_last; ++i) {
    expensive_checks[i] = an_expensive_check();
  }  /* for */
}  /* checking_early_init */


an_expensive_check_scope f_expensive_checking(an_expensive_check_kind kind)
/*
Return a guard that stays alive through the controlled statement.
*/
{
  return an_expensive_check_scope(kind);
}  /* f_expensive_checking */


an_expensive_check_scope::an_expensive_check_scope(
                                                  an_expensive_check_kind kind)
/*
Enable this invocation and push its check kind onto the counter stack when
reporting is configured.  Disabled checks leave the parent counter active.
*/
{
  check_assertion(0 <= kind && kind < eck_last);
  this->enabled = !expensive_checks[kind].disabled;
#if EXPENSIVE_CHECKING_REPORTING
  if (this->enabled) {
    check_assertion(expensive_checking_stack != NULL);
    expensive_checking_stack->push_back(kind);
    if (expensive_checks[kind].calls != ~(uint64_t)0) {
      ++expensive_checks[kind].calls;
    }  /* if */
  }  /* if */
#endif /* EXPENSIVE_CHECKING_REPORTING */
}  /* an_expensive_check_scope::an_expensive_check_scope */


an_expensive_check_scope::an_expensive_check_scope(
                                    an_expensive_check_scope &&other) noexcept
/*
Transfer ownership of the invocation without changing its stack entry.
*/
  : enabled(other.enabled)
{
  other.enabled = FALSE;
}  /* an_expensive_check_scope::an_expensive_check_scope */


an_expensive_check_scope::~an_expensive_check_scope()
/*
Finish this invocation and restore its parent's counter on scope exit.
*/
{
#if EXPENSIVE_CHECKING_REPORTING
  if (this->enabled) {
    check_assertion(expensive_checking_stack != NULL &&
                    !expensive_checking_stack->is_empty());
    expensive_checking_stack->pop_back();
  }  /* if */
#endif /* EXPENSIVE_CHECKING_REPORTING */
}  /* an_expensive_check_scope::~an_expensive_check_scope */

#endif /* EXPENSIVE_CHECKING */

a_boolean disable_expensive_check(a_const_char *name)
/*
Resolve a textual name once while processing a command-line option.  "all"
disables every optional check.  Unknown names are rejected by the caller.
In a non-expensive DEBUG build, validate the name without creating state.
*/
{
  a_boolean found = FALSE;

  for (int i = 0; i < eck_last; ++i) {
    if (strcmp(name, "all") == 0 ||
        strcmp(name, expensive_check_configs[i].name) == 0) {
#if EXPENSIVE_CHECKING
      expensive_checks[i].disabled = TRUE;
#endif /* EXPENSIVE_CHECKING */
      found = TRUE;
    }  /* if */
  }  /* for */
  return found;
}  /* disable_expensive_check */

#if EXPENSIVE_CHECKING_REPORTING

void f_tally_expensive_op(uint64_t iterations)
/*
Charge work in a checking helper to the innermost active check.  Ignore work
outside checking scopes.
*/
{
  if (expensive_checking_stack != NULL &&
      !expensive_checking_stack->is_empty()) {
    an_expensive_check_kind kind = expensive_checking_stack->back_elem();
    uint64_t               &count = expensive_checks[kind].iterations;
    uint64_t               limit = ~(uint64_t)0;

    count = iterations > limit - count ? limit : count + iterations;
  }  /* if */
}  /* f_tally_expensive_op */


void analyze_expensive_checking()
/*
Analyze completed work totals independently of counting.  In DEBUG builds,
report checks that reached both limits, using the same configuration as
command-line lookup to identify the disable option.  This runs once at the
end of a compilation.
*/
{
  for (int i = 0; i < eck_last; ++i) {
    const an_expensive_check &check = expensive_checks[i];
    const an_expensive_check_config &config = expensive_check_configs[i];

    if (check.calls != 0 && check.iterations >= config.alarm_iterations &&
        check.iterations / check.calls >= config.alarm_ratio) {
      /* Direct allocation avoids dependencies on front-end memory management
         during final reporting. */
      using a_report_string = Allocated_string<Direct_allocator>;

      a_report_string
                ratio(an_expensive_check_number{check.iterations,
                                                check.calls});
      a_report_string
                iterations(an_expensive_check_number{check.iterations});
      a_report_string
                calls(an_expensive_check_number{check.calls});
      a_report_string
                alarm_ratio(an_expensive_check_number{config.alarm_ratio});
      a_report_string
                alarm_iterations(
                      an_expensive_check_number{config.alarm_iterations});
      size_t    value_width = max_val(ratio.length(),
                                      max_val(iterations.length(),
                                              calls.length()));
      a_report_string
                report("Expensive check alarm: ", config.name, "\n",
                       "  Average work: ", left_pad(value_width, ' ', ratio),
                       " operations/call (threshold: ", alarm_ratio, ")\n",
                       "  Total work:   ",
                       left_pad(value_width, ' ', iterations),
                       " operations      (minimum: ", alarm_iterations, ")\n",
                       "  Invocations:  ", left_pad(value_width, ' ', calls),
                       "\n",
                       "  Disable with: --disable-expensive-check=",
                       config.name);

      print(report, f_debug);
    }  /* if */
  }  /* for */
}  /* analyze_expensive_checking */

#endif /* EXPENSIVE_CHECKING_REPORTING */

#endif /* !STANDALONE_UTILITY_PROGRAM && (EXPENSIVE_CHECKING || DEBUG) */

void checking_cleanup()
/*
Release resources owned by checking after a compilation.  This hook runs
regardless of whether expensive checking or reporting is configured.
*/
{
#if EXPENSIVE_CHECKING_REPORTING && !STANDALONE_UTILITY_PROGRAM
  delete_direct(&expensive_checking_stack);
#endif /* EXPENSIVE_CHECKING_REPORTING && !STANDALONE_UTILITY_PROGRAM */
}  /* checking_cleanup */

END_EDG_NAMESPACE
