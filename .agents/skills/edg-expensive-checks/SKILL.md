---
name: edg-expensive-checks
description: >-
  Add or instrument optional expensive front-end checks, and tune their
  work-count alarms from test runs, including targeted outlier exemptions.
  Use for expensive_checking, tally_expensive_op, or alarm threshold changes.
---

# Adding and tuning expensive checks

The API is last in `src/checking.h`; implementation and configuration live in
`src/checking.c`. Follow **edg-cpfe-style**, **edg-cpfe-build-test**, and
**edg-agent-temp-files** for source style, Docker verification, and scratch
locations. See [the overview](../../../doc/source/int_overview.rst) for API
semantics.

## Adding a check

- Add an `eck_...` enumerator with a comment describing the check, and a
  matching `{name, alarm_ratio, alarm_iterations}` configuration entry in the
  same order. The configuration name also supplies the command-line name.
- Guard validation with `if (expensive_checking(eck_example)) { ... }`.
  The condition binds a guard that handles entry and exit automatically.
  Keep this class-based API: Manage the counter stack in a per-thread
  `Dyn_array` inside the guard implementation. Each guard needs only an
  enabled flag. Put invocations on separate lines because the macro uses
  `__LINE__` to name its local guard.
- Place `tally_expensive_op(n)` inside expensive loops or shared helpers to
  measure nodes visited or candidates compared. Nested scopes charge only
  the innermost enabled check. A tally once per invocation measures volume
  but cannot reveal increasing work per invocation.
- Use `EXPENSIVE_CHECKING_REPORTING` for reporting machinery. It derives from
  EXPENSIVE_CHECKING and DEBUG. Counting is unconditional in these builds;
  alarm analysis and output happen only at compilation exit. Without
  reporting, tallies do not evaluate their arguments. Without expensive
  checking, the checking condition is an inline constexpr FALSE.
- Keep `checking_cleanup()` available and called in every configuration.
  Guard only its reporting-specific work, not the hook or its callers. It
  releases direct stack storage after final analysis on both exit paths;
  initialization and cleanup also handle unfinished checks after non-local
  exits.

## Tuning before finishing

1. Temporarily set the check's limits to zero and rebuild the DEBUG front
   ends. Run with `edgy -M`; its default faster mode disables expensive
   checks. Use the build environment matching each selected configuration.
2. Cover ordinary inputs, imported/generated tests, large system headers,
   and relevant stress cases. A smoke suite alone cannot establish global
   defaults. Before finalizing global limits, validate against the full
   suite and supported configuration matrix using the build/test skill.
3. Read measurements directly from the run archives:

   ```bash
   python3 .agents/skills/edg-expensive-checks/scripts/collect_counts.py \
     .tmp/agent-expensive-tuning/runs \
     --csv .tmp/agent-expensive-tuning/counts.csv
   ```

   The CSV retains the test artifact and case for each report. Compare total
   iterations and ratios per check and test family; both limits must be
   reached. Choose headroom for ordinary workloads without hiding unusually
   costly scans. Variants are correlated observations, and explicitly
   disabled checks are absent from the sample.
4. Resolve remaining alarms during tuning. For common input families, keep
   checking enabled and adjust overly restrictive limits. For genuine
   high-cost outliers, add `--disable-expensive-check=<name>` to the affected
   tests, naming only the costly check rather than `all`. Preserve diagnostic
   bodies and expected statuses when updating recording command headers and
   expectation option identities.
5. Restore the tuned limits, rebuild, and rerun affected tests and retained
   high-end controls. Inspect run archives and change logs for remaining
   alarms and unrelated differences. Do not record calibration alarms with
   `-W` or disable a check to hide a validation failure. Report coverage and
   any unresolved alarms before considering tuning complete.

Verify DEBUG/non-reporting builds when adding a check. If changing stack
machinery, also exercise nesting, growth, ordinary scope exits, moves without
copy elision, cleanup after non-local exits, and silent counting until final
analysis. Update the pending Changes entry for behavior
changes, summarize the chosen limits and exemptions, and remove scratch runs.
