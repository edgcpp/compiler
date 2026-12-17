# C++/CLI Test Suite

Tests for the front end's C++/CLI (`--cppcli`) support, contributed by
Microsoft from the MSVC IntelliSense front-end test kit (`edg_tests`).
Most tests are C++/CLI; a few exercise the C++ features the C++/CLI work
relies on.

This is an **opt-in** suite (see `tests/.edgy/config.json`): `edgy` runs
it only when named explicitly (e.g. `edgy cppcli`), not for a bare `edgy`
or `edgy all`, because it needs a .NET `mscorlib` that is not part of this
repository.

## The mscorlib requirement

Every `--cppcli` compilation implicitly loads `mscorlib.dll`. Non-Windows
front ends read only *portable* assemblies (a converted metadata format),
which a Windows front end built with `WRITE_CPPCLI_PORTABLE_ASSEMBLIES`
produces. Microsoft assemblies must not be committed to this repository;
the repository's `.gitignore` does not cover them, so keep the generated
file outside the tree or add its location to `.git/info/exclude`.

Generate a portable `mscorlib.dll` once on Windows (Visual Studio with the
C++ workload, .NET Framework 4.x installed):

1. Build SoftFloat for MSVC and point `EDG_SOFTFLOAT_INCLUDE_PATH` and
   `EDG_SOFTFLOAT_LIB_PATH` at it (the recipe is in
   `.github/workflows/strict-build-check.yml`, job "Windows MSVC").
2. From a "x64 Native Tools" command prompt at the repository root:

   ```bat
   set "CL=/DWRITE_CPPCLI_PORTABLE_ASSEMBLIES=1"
   cmake --preset windows-msvc-debug -B build\msvc-portable
   ninja -C build\msvc-portable cpfe
   ```

3. In an empty directory containing a trivial `t.cpp`:

   ```bat
   set "LIBPATH=C:\Windows\Microsoft.NET\Framework\v4.0.30319"
   <repo>\build\msvc-portable\bin\cpfe.exe --cppcli ^
       --set_flag generate_portable_assemblies --no_code_gen t.cpp
   ```

   This writes the portable `mscorlib.dll` into the current directory.

This contribution intentionally omits per-test diagnostic recordings:
their exact output can vary with the `mscorlib` used. The suite therefore
checks each test's pass/fail status and the known exceptions below, but does
not compare diagnostic text or locations.

## Running

The front end searches the directory named by
`EDG_CPPCLI_PORTABLE_ASSEMBLY_PATH`, then `<repo>/ms_assemblies` (the
default `CPPCLI_PORTABLE_ASSEMBLY_PATH` of the Linux configurations).
Either copy the file to `<repo>/ms_assemblies/mscorlib.dll` (and add
`/ms_assemblies/` to `.git/info/exclude`), or set the variable inside the
container:

```bash
edg-docker-test --non-interactive cppcli
edg-exec -- ". build/gcc/environment.sh && \
  EDG_CPPCLI_PORTABLE_ASSEMBLY_PATH=/edg/workspace/<dir> edgy cppcli"
```

Without the assembly every C++/CLI test reports `CATASTROPHE` (cannot open
metadata file "mscorlib.dll").

## Known failures

The expectations in `tests/expectations/<config>/cppcli.log` record the
cases that do not pass today. They include possible front-end bugs
(e.g. `g11299a` asserts in `scan_cli_property_or_event_head` under
`edg_x86_64_cp`), cases whose expected diagnostics differ from current
behavior, `x7729`..`x7731` (they include `<stdio.h>`, which does not
resolve in the Linux test environment), and `cp`/`cn` tests that need
generated code, which C++/CLI does not lower to C.
