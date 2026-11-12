# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Compare rematerialized directories with readable fixture expectations.'''

import difflib

from pathlib import Path

import pytest

from rematerialize_helpers import Rematerializer, describe_run, rematerializer

CASES = Path(__file__).with_name('rematerialize_cases')


@pytest.mark.parametrize(
  'case',
  sorted(path for path in CASES.iterdir() if path.is_dir()),
  ids = lambda path: path.name
)
def test_rematerialize(case: Path, rematerializer: Rematerializer,
                      pytestconfig: pytest.Config) -> None:
  run = rematerializer.run_case(case)
  error_path = case / 'expected.stderr'
  expected_stderr = (
    error_path.read_text(encoding = 'utf-8') if error_path.exists() else ''
  )
  assert run.process.stderr == expected_stderr
  actual = describe_run(run.path)
  expected_path = case / 'expected.txt'
  if pytestconfig.getoption('--update-rematerialize'):
    expected_path.write_text(actual, encoding = 'utf-8')
  expected = expected_path.read_text(encoding = 'utf-8')
  if actual != expected:
    actual_path = run.path.parent / 'actual.txt'
    actual_path.write_text(actual, encoding = 'utf-8')
    difference = ''.join(difflib.unified_diff(
      expected.splitlines(keepends = True),
      actual.splitlines(keepends = True),
      fromfile = str(expected_path),
      tofile = str(actual_path)
    ))
    description = (case / 'description.txt').read_text(encoding = 'utf-8')
    pytest.fail(description + '\n' + difference, pytrace = False)
