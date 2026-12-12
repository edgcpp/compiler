---
name: edg-cpfe-build-test
description: >-
  Builds and tests the EDG C++ front end in Docker via edg-exec and
  edg-docker-test, and records expectations with -W. Use when building
  cpfe, running edgy filters, recording output, or choosing postures.
  For good/bad commit bisection, use skill edg-cpfe-bisect.
---

# EDG cpfe build and test

Prefer Docker. Put `dev_tools/bin` on `PATH` (direnv /
[HACKING.md](../../../HACKING.md)).
Project root = directory containing `src/cfe.c` and `dev_tools/`.

## Build

Day posture (debug GCC):

```bash
edg-exec -- cmake --preset linux-gcc-debug
edg-exec --wdir build/gcc -- ninja
edg-exec --wdir build/gcc -- ninja cpfe      # C++ → lowered C (.int.c)
edg-exec --wdir build/gcc -- ninja cpfe-cp   # C++ → C++ from IL
```

- Default dirs: `build/gcc`, `bases/docker/dev-env/gcc` (`EDG_BASE`).
- Changing which macros a build uses (`cmake/macro-conf/*.cmakedef`,
  `EDG_MACRO_CONF`, new presets): skill **edg-cmakedef-build-config**.
- Clang: preset `linux-clang-debug` → `build/clang`.
- Shell in container (cwd → `/edg/workspace`): `edg-exec` or
  `edg-docker-shell`.
- If `src/defines.h` is swapped for reproduction, one binary may not build;
  that can be expected. Prefer CMake presets from `CMakePresets.json` when
  possible ([BUILD.md](../../../BUILD.md)).

## Test

```bash
edg-docker-test --non-interactive              # day posture, no AcknowlEDG
edg-docker-test --non-interactive rma          # ~2k tests, quick smoke
edg-docker-test --non-interactive --posture=quick-c-fe sandbox/foo
edg-docker-test --dry-run rma
```

- **`--non-interactive`**: do not launch AcknowlEDG (required for unattended
  agent runs).
- Filters: one edgy-style argument (comma-separated OK).
- Postures: `day`, `night`, `quick-c-fe`, `extensive`, or
  `--posture=@file.json`.
- Results: `tests/runs/<timestamp>/<config>/` (e.g. `changes.elog`,
  `executed.elist`). Empty / no unexpected diffs means a clean match.
- `edg-docker-test` is for the standard front-end change workflow, where the
  user wants these results kept. For ad-hoc runs and experiments, use
  `edgy --runs-dir` instead (skill **edg-agent-temp-files**); if you still use
  `edg-docker-test` for a throwaway run, pass `--discard-test-results`.
- `EDG_TEST_HOME` (must contain `.edgy/config.json`) overrides the test home
  but a host value is **not** forwarded into the container by
  `edg-docker-test`; set it inside an `edg-exec` command string (see
  **edg-agent-temp-files**).

First-test walkthrough:
[FIRST_TEST.md](../../../dev_annex/tutorials/FIRST_TEST.md).

### Platform tests (`host_envir.c`)

`tests/platform/` holds pass/fail CTest tests of the host interface
(`src/host_envir.c`), linked against cpfe's objects (`cpfe-objs`). They are
not edgy tests. Run them after changing `host_envir.c` / `host_util.h`:

```bash
edg-exec --wdir build/gcc -- ninja host_envir_test
edg-exec --wdir build/gcc -- ctest -L host_envir --output-on-failure
```

- One process per case; the driver is `bin/host_envir_test <case>` (or
  `--list`), run in `build/gcc/tests/platform/scratch/<case>/`.
- Add a case to the driver's table **and** `HOST_ENVIR_CASES` in
  `tests/platform/CMakeLists.txt` (`host_envir.registry_in_sync` checks).
- `known_issue`-labeled cases are `WILL_FAIL` on the hosts with the defect;
  fixing the defect means removing them from `HOST_ENVIR_KNOWN_ISSUES`.
- CI: every job in `strict-build-check.yml` (Windows/macOS release, Linux
  GCC/Clang debug and release, i686 release) and the `ci-toolchain.yml`
  build jobs. `-DEDG_BUILD_PLATFORM_TESTS=OFF` skips them.

## Recording expected output

1. Add or fix the test under `tests/tests/<suite>/`.
2. Record:

   ```bash
   edg-docker-test --non-interactive -W path/within/suite
   ```

3. Recordings live beside the test in a `.<name>.rto/` directory. The default
   uses `default.*`; other configurations use their own names. Keep overrides
   that differ from the nearest inherited recording.
4. Re-run without `-W` to confirm a clean match before asking to commit.

Expectations and recordings follow the same parent chain, configured by the
optional `inheritance` map in `tests/.edgy/config.json`. Its required
`default_config` field selects the root (`edg_x86_64` in this test home).
Unspecified parents fall back to that root. Expectation files contain deltas
from the parent's **effective** expectations; an explicit
`...:PASS:` overrides an inherited failure. `edgy -W` records expectation
ancestors before descendants and deduplicates recordings after all workers
finish, across all known configurations in each touched directory.

To adopt a new parent, update the inheritance map and let missing recordings
and expectation lines inherit through the new chain. Keep explicit child
overrides; normal recording and deduplication remove redundant ones. Do not
materialize the old default fallback as new child overrides. See "Expectation
Inheritance" in `doc/source/testing.rst`.

## Finding a regressing or fixing commit

Use skill **edg-cpfe-bisect** (`edg-docker-test-bisect` /
[TEST_BISECT.md](../../../dev_annex/tutorials/TEST_BISECT.md)).

## Broad / risky changes

For fixes that may change diagnostics or IL widely (e.g. `overload.c`):

1. Rebuild in Docker and compare with
   `edg-docker-test --non-interactive …`. Do **not** invent a local `-W`
   baseline just for the change. Expectations on **`origin/main`** are kept
   stable by CI and the Docker workflow, so a clean tree at that tip should
   match recorded output; diffs that appear in this run’s elog files are
   (with high confidence) caused by the change under test.
2. Inspect `tests/runs/<timestamp>/<config>/changes.elog` (and
   `improvements.elog` / `regressions.elist`). Expect a few intentional
   diffs; no true regressions.
3. Only use `-W` when deliberately updating expectations for those
   intentional diffs — never as a substitute for the `origin/main`
   baseline.

Full-suite runs are slow (~tens of minutes); prefer targeted filters when safe.
