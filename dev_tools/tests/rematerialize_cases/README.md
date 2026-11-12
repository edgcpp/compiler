Each directory is an end-to-end example for `edg-rematerialize-test-run`:

- `description.txt` explains the behavior being exercised.
- `before/` is a complete test home, including its configuration. The examples
  use the inheritance chain `root ← parent ← child`.
- `input.diff` is the Git diff applied to that test home. Paths start with
  `tests/`, just as they do in the repository.
- `expected.txt` describes the entire resulting run directory, sorted by path.
  Every `=== path ===` section contains the exact text of that file. A path
  ending in `/` denotes a directory; a file section with no content denotes
  an empty file. Files without a final newline have an explicit marker.
- All cases must succeed. Cases with `expected.stderr` must emit that exact
  standard error output; the others must have no standard error output.

Run archives appear as directories ending in `.rt.tar/`. Their member names
and contents, including metadata, are compared in full. Archive compression,
member order, timestamps, and ownership are excluded from the comparison.
All other files and directories, including `patched-tests/`, are included.

Run these cases using the existing pytest entry point:

```sh
PYTHONPATH=dev_tools/pylibs python3 -m pytest dev_tools/tests/test_rematerialize.py
```

On failure, pytest shows a unified diff and leaves `actual.txt` next to the
generated run in its temporary directory. To regenerate expectations after
an intentional behavior change:

```sh
PYTHONPATH=dev_tools/pylibs python3 -m pytest dev_tools/tests/test_rematerialize.py \
  --update-rematerialize
```

Use `-k redundant`, for example, to select one case. Review the resulting
changes to `expected.txt` before accepting them. To add an example, create a
case directory with its description, starting tree, and patch, then run it
with `--update-rematerialize` to produce its expected output.

Large-input, archive-streaming, and provider integration checks remain in
`test_rematerialize_robustness.py`.
