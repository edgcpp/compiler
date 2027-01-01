# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

import asyncio
import unittest

from pathlib import Path
from types import SimpleNamespace
from typing import Any, List, Tuple
from unittest.mock import AsyncMock, patch

from edgtest.exec import invoke_tested_process
from edgtest.filter import BuildConstants


class ExpensiveCheckOptionTests(unittest.TestCase):
  def invoke(self, debug: bool, args: List[str],
               injected: List[str]) -> Tuple[Any, Tuple[int, str]]:
    constants = BuildConstants(
      '1.0',
      'test',
      f"#define DEBUG {int(debug)}\n",
      frozenset(),
      frozenset()
    )
    invoke = AsyncMock(return_value = 0)
    with patch('edgtest.exec.get_command', return_value = (['cpfe'], 'cpfe')):
      with patch('edgtest.exec.invoke_recorded_process', invoke):
        result = asyncio.run(invoke_tested_process(
          SimpleNamespace(filter = None),
          None,
          args,
          injected,
          Path('.'),
          {},
          constants,
          None,
          debug = False,
          faster_mode = True
        ))
    return invoke.call_args, result

  def test_debug_build_retains_and_injects_controls(self) -> None:
    args = [
      '--disable-expensive-check',
      'symbol_table',
      '--il_display',
      'test.c',
    ]
    call, result = self.invoke(True, args, [])
    self.assertEqual(call.args[1], args)
    self.assertIn(
      '--disable-expensive-check=all',
      call.kwargs['injected_command_args']
    )
    self.assertIn(
      '--disable-expensive-check=checking_pragmas',
      call.kwargs['injected_command_args']
    )
    self.assertIn('--disable-expensive-check symbol_table', result[1])

  def test_release_omits_controls_and_preserves_recording_identity(self) -> None:
    args = [
      '--c++20',
      '--disable-expensive-check=symbol_table',
      '--disable-expensive-check=checking_pragmas',
      '--il_display',
      'test.c',
    ]
    injected = ['--sys_include', 'headers']
    original_args = args.copy()
    original_injected = injected.copy()
    call, result = self.invoke(False, args, injected)
    self.assertEqual(call.args[1], ['--c++20', '--il_display', 'test.c'])
    self.assertEqual(
      call.kwargs['injected_command_args'],
      ['--sys_include', 'headers', '--no_wrap_diagnostics']
    )
    self.assertIn('--disable-expensive-check=symbol_table', result[1])
    self.assertIn('--disable-expensive-check=checking_pragmas', result[1])
    self.assertEqual(args, original_args)
    self.assertEqual(injected, original_injected)

  def test_debug_config_detection(self) -> None:
    for value, expected in [('1', True), ('TRUE', True), ('0', False)]:
      with self.subTest(value = value):
        constants = BuildConstants(
          '1.0',
          'test',
          f"#define DEBUG {value}\n",
          frozenset(),
          frozenset()
        )
        self.assertEqual(constants.debug, expected)


if __name__ == '__main__':
  unittest.main()
