# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Tests for edg-compare-gen-c.

Run with: python3 -m unittest discover -s dev_tools/tests
'''

import subprocess
import sys
import tempfile
import unittest

from pathlib import Path

DEV_TOOLS_DIR = Path(__file__).resolve().parents[1]
COMPARE_TOOL_PATH = DEV_TOOLS_DIR / 'bin' / 'edg-compare-gen-c'

class CompareGenCTests(unittest.TestCase):
  '''Comparisons of one generated C file in each of two directories.'''

  def setUp(self) -> None:
    tmp_dir = tempfile.TemporaryDirectory()
    self.addCleanup(tmp_dir.cleanup)
    self.first_dir = Path(tmp_dir.name) / 'first'
    self.second_dir = Path(tmp_dir.name) / 'second'
    self.first_dir.mkdir()
    self.second_dir.mkdir()

  def run_tool(self) -> 'subprocess.CompletedProcess[str]':
    return subprocess.run(
      [
        sys.executable,
        str(COMPARE_TOOL_PATH),
        str(self.first_dir),
        str(self.second_dir),
      ],
      stdout = subprocess.PIPE,
      stderr = subprocess.STDOUT,
      universal_newlines = True
    )

  def compare(self, first_text: str,
              second_text: str) -> 'subprocess.CompletedProcess[str]':
    (self.first_dir / 'x.int.c').write_text(first_text)
    (self.second_dir / 'x.int.c').write_text(second_text)
    return self.run_tool()

  def assert_match(self, first_text: str, second_text: str) -> None:
    result = self.compare(first_text, second_text)
    self.assertEqual(result.returncode, 0, result.stdout)
    self.assertIn('1 of 1 generated C files match.', result.stdout)

  def assert_mismatch(self, first_text: str, second_text: str) -> None:
    result = self.compare(first_text, second_text)
    self.assertEqual(result.returncode, 1, result.stdout)
    self.assertIn('x.int.c: the generated C differs:', result.stdout)

  def test_identical(self) -> None:
    self.assert_match('int x = 1;\n', 'int x = 1;\n')

  def test_layout_is_ignored(self) -> None:
    self.assert_match(
      '/* Mon Dec  7 14:28:10 2026 */\n# 1 "a.c"\nint x = a +\n# 2\n1;\n',
      '/* Tue Dec  8 09:01:02 2026 */\n# 1 "a.c"\nint  x = a + 1;\n'
    )

  def test_dates_and_times_are_equal(self) -> None:
    self.assert_match(
      'char *d = "Oct  7 2026", *t = "17:16:23";\n'
      'char *s = "Nov 24 2026 17:14:57";\n',
      'char *d = "Dec 12 2026", *t = "08:00:01";\n'
      'char *s = "Nov 24 2026 17:19:12";\n'
    )

  def test_other_strings_differ(self) -> None:
    self.assert_mismatch('char *s = "abc";\n', 'char *s = "abd";\n')

  def test_punctuators_are_not_merged(self) -> None:
    self.assert_mismatch('x = a++ + b;\n', 'x = a + ++b;\n')
    self.assert_mismatch('x = a - -b;\n', 'x = a -- b;\n')
    self.assert_mismatch('x = a < <= b;\n', 'x = a << = b;\n')

  def test_numbers_are_not_merged(self) -> None:
    self.assert_mismatch('x = 1e+5;\n', 'x = 1e +5;\n')
    self.assert_mismatch('x = 12;\n', 'x = 1 2;\n')

  def test_renumbered_temporaries_match(self) -> None:
    self.assert_match(
      'int __T1, __T2; __T1 = __T2;\n',
      'int __T8, __T139; __T8 = __T139;\n'
    )

  def test_temporaries_are_renumbered_per_function(self) -> None:
    # One run can reuse a number for the temporaries of different functions
    # where another does not.
    self.assert_match(
      'void f(void) { int __T1; __T1 = 0; }\n'
      'void g(void) { int __T1; __T1 = 1; }\n',
      'void f(void) { int __T1; __T1 = 0; }\n'
      'void g(void) { int __T2; __T2 = 1; }\n'
    )

  def test_different_temporaries_differ(self) -> None:
    self.assert_mismatch(
      'int __T1, __T2; __T1 = __T2;\n',
      'int __T8, __T9; __T8 = __T8;\n'
    )

  def test_missing_file(self) -> None:
    (self.first_dir / 'x.int.c').write_text('int x;\n')
    result = self.run_tool()
    self.assertEqual(result.returncode, 1, result.stdout)
    self.assertIn('x.int.c: missing', result.stdout)
    self.assertIn('0 of 1 generated C files match.', result.stdout)

if __name__ == '__main__':
  unittest.main()
